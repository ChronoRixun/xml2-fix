#include "iat_hook.hpp"

#include <algorithm>
#include <cstddef>
#include <cstring>
#include <mutex>
#include <vector>

namespace iat_hook
{
	namespace
	{
		bool allow_single_thunk = true;
		table_reporter report_table = nullptr;

		struct matched_slot
		{
			IMAGE_THUNK_DATA* table;
			std::size_t index;
			ULONG_PTR original;
			ULONG_PTR last_written;
		};

		std::mutex slot_mutex;
		std::vector<matched_slot> remembered_slots;

		void report_import_form(const HMODULE module, const IMAGE_IMPORT_DESCRIPTOR* imports)
		{
			if (!report_table || !imports->Name) return;
			bool names = false, single = false;
			for (auto* desc = imports; desc->Name; ++desc)
			{
				names |= desc->OriginalFirstThunk != 0;
				single |= desc->OriginalFirstThunk == 0;
			}
			report_table(module, single ? (names ? table_form::mixed : table_form::single_thunk) : table_form::name_table,
			             allow_single_thunk);
		}

		void* hook_single_thunk(std::byte* base, const DWORD image_size, const DWORD first_thunk,
		                       const char* dll, const char* name, const WORD ordinal, void* replacement)
		{
			// Zero must stay reserved for the table terminator.
			if (!replacement || !first_thunk || first_thunk >= image_size) return nullptr;
			// Use the loader's final address for forwarded exports. A bound slot can match too
			// if its address is still valid. An unknown detour or stale binding cannot identify an import.
			const HMODULE dependency = GetModuleHandleA(dll);
			if (!dependency) return nullptr;
			const auto by_name = name ? reinterpret_cast<ULONG_PTR>(GetProcAddress(dependency, name)) : 0;
			const auto by_ordinal = ordinal ? reinterpret_cast<ULONG_PTR>(GetProcAddress(dependency, MAKEINTRESOURCEA(ordinal))) : 0;
			if (!by_name && !by_ordinal) return nullptr;
			const auto is_target = [=](ULONG_PTR address) { return address && (address == by_name || address == by_ordinal); };

			auto* table = reinterpret_cast<IMAGE_THUNK_DATA*>(base + first_thunk);
			const std::size_t count = (image_size - first_thunk) / sizeof(*table);
			const std::lock_guard lock(slot_mutex);
			// A different owner may have replaced the slot, or the loader may have reused
			// the image's base. Only trust a cached slot while it holds what we put there.
			std::erase_if(remembered_slots, [=](const matched_slot& entry) {
				return entry.table == table && (entry.index >= count || table[entry.index].u1.Function != entry.last_written);
			});
			auto cached = std::ranges::find_if(remembered_slots, [=](const matched_slot& entry) {
				return entry.table == table && is_target(entry.original);
			});

			std::size_t index = count;
			ULONG_PTR original = 0;
			if (cached != remembered_slots.end())
			{
				index = cached->index;
				original = cached->original;
			}
			else
			{
				for (std::size_t i = 0; i < count && table[i].u1.Function; ++i)
				{
					if (!is_target(table[i].u1.Function)) continue;
					// Two candidate slots could be unrelated exports sharing an address.
					if (index != count) return nullptr;
					index = i;
					original = table[i].u1.Function;
				}
				if (index == count) return nullptr;
			}

			const auto written = reinterpret_cast<ULONG_PTR>(replacement);
			auto& slot = table[index].u1.Function;
			const auto previous = cached != remembered_slots.end() ? cached->last_written : original;
			if (cached == remembered_slots.end() && written != original)
			{
				// Allocate the cache entry before changing the slot.
				remembered_slots.push_back({table, index, original, previous});
				cached = remembered_slots.end() - 1;
			}
			DWORD protection = 0;
			if (!VirtualProtect(&slot, sizeof(slot), PAGE_READWRITE, &protection))
			{
				if (cached != remembered_slots.end() && cached->last_written == original) remembered_slots.erase(cached);
				return nullptr;
			}
			const auto observed = InterlockedCompareExchangePointer(reinterpret_cast<void* volatile*>(&slot), replacement,
			                                                     reinterpret_cast<void*>(previous));
			VirtualProtect(&slot, sizeof(slot), protection, &protection);
			if (cached != remembered_slots.end())
			{
				if (observed != reinterpret_cast<void*>(previous) || written == original) remembered_slots.erase(cached);
				else cached->last_written = written;
			}
			return observed == reinterpret_cast<void*>(previous) ? observed : nullptr;
		}
	}

	void configure(const bool single_thunk_enabled, const table_reporter report)
	{
		allow_single_thunk = single_thunk_enabled;
		report_table = report;
	}

	void* hook(const HMODULE module, const char* dll, const char* function, const WORD ordinal, void* replacement)
	{
		if (!module)
		{
			return nullptr;
		}

		auto* base = reinterpret_cast<std::byte*>(module);
		const auto* dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(base);
		const auto* nt = reinterpret_cast<const IMAGE_NT_HEADERS*>(base + dos->e_lfanew);
		const auto& directory = nt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_IMPORT];
		if (!directory.VirtualAddress)
		{
			return nullptr;
		}

		const auto* imports = reinterpret_cast<const IMAGE_IMPORT_DESCRIPTOR*>(base + directory.VirtualAddress);
		report_import_form(module, imports);
		for (auto* import = imports; import->Name; ++import)
		{
			if (_stricmp(reinterpret_cast<const char*>(base + import->Name), dll) != 0)
			{
				continue;
			}
			if (!import->OriginalFirstThunk)
			{
				if (allow_single_thunk)
				{
					if (auto* previous = hook_single_thunk(base, nt->OptionalHeader.SizeOfImage, import->FirstThunk,
					                                      dll, function, ordinal, replacement))
					{
						return previous;
					}
				}
				continue;
			}

			const auto* names = reinterpret_cast<const IMAGE_THUNK_DATA*>(base + import->OriginalFirstThunk);
			auto* addresses = reinterpret_cast<IMAGE_THUNK_DATA*>(base + import->FirstThunk);
			for (; names->u1.AddressOfData; ++names, ++addresses)
			{
				bool match = false;
				if (IMAGE_SNAP_BY_ORDINAL(names->u1.Ordinal))
				{
					match = ordinal && IMAGE_ORDINAL(names->u1.Ordinal) == ordinal;
				}
				else if (function)
				{
					const auto* by_name = reinterpret_cast<const IMAGE_IMPORT_BY_NAME*>(base + names->u1.AddressOfData);
					match = std::strcmp(by_name->Name, function) == 0;
				}
				if (!match)
				{
					continue;
				}

				DWORD old_protect = 0;
				if (!VirtualProtect(&addresses->u1.Function, sizeof(void*), PAGE_READWRITE, &old_protect)) return nullptr;
				auto* previous = reinterpret_cast<void*>(addresses->u1.Function);
				addresses->u1.Function = reinterpret_cast<ULONG_PTR>(replacement);
				VirtualProtect(&addresses->u1.Function, sizeof(void*), old_protect, &old_protect);
				return previous;
			}
		}
		return nullptr;
	}
}
