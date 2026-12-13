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

		void* hook_single_thunk(std::byte* base, const DWORD image_size, const IMAGE_IMPORT_DESCRIPTOR* imports,
		                       const char* dll, const char* name, const WORD ordinal, void* replacement)
		{
			// Zero must stay reserved for the table terminator.
			if (!replacement) return nullptr;
			// Use the loader's final address for forwarded exports. A bound slot can match too
			// if its address is still valid. An unknown detour or stale binding cannot identify an import.
			const HMODULE dependency = GetModuleHandleA(dll);
			if (!dependency) return nullptr;
			const auto by_name = name ? reinterpret_cast<ULONG_PTR>(GetProcAddress(dependency, name)) : 0;
			const auto by_ordinal = ordinal ? reinterpret_cast<ULONG_PTR>(GetProcAddress(dependency, MAKEINTRESOURCEA(ordinal))) : 0;
			if (!by_name && !by_ordinal) return nullptr;
			const auto is_target = [=](ULONG_PTR address) { return address && (address == by_name || address == by_ordinal); };

			const std::lock_guard lock(slot_mutex);
			matched_slot match{};
			for (auto* desc = imports; desc->Name; ++desc)
			{
				const DWORD rva = desc->FirstThunk;
				if (desc->OriginalFirstThunk || !rva || rva >= image_size || rva % alignof(IMAGE_THUNK_DATA) ||
				    _stricmp(reinterpret_cast<const char*>(base + desc->Name), dll)) continue;

				auto* table = reinterpret_cast<IMAGE_THUNK_DATA*>(base + rva);
				const std::size_t limit = (image_size - rva) / sizeof(*table);
				std::size_t count = 0;
				while (count < limit && table[count].u1.Function) ++count;
				// A foreign write or a reloaded image can replace one of our hooks.
				std::erase_if(remembered_slots, [=](const matched_slot& entry) {
					return entry.table == table && (entry.index >= count || table[entry.index].u1.Function != entry.last_written);
				});
				for (std::size_t i = 0; i < count; ++i)
				{
					const auto current = table[i].u1.Function;
					const auto cached = std::ranges::find_if(remembered_slots, [=](const matched_slot& entry) {
						return entry.table == table && entry.index == i;
					});
					// Use the original identity even when a hook's address is itself an export.
					const auto original = cached != remembered_slots.end() ? cached->original : current;
					if (!is_target(original)) continue;
					if (match.table == table && match.index == i) continue;
					// Aliases remain ambiguous across descriptors for the same DLL.
					if (match.table) return nullptr;
					match = {table, i, original, current};
				}
			}
			if (!match.table) return nullptr;

			const auto written = reinterpret_cast<ULONG_PTR>(replacement);
			auto& slot = match.table[match.index].u1.Function;
			const auto previous = match.last_written;
			auto cached = std::ranges::find_if(remembered_slots, [&](const matched_slot& entry) {
				return entry.table == match.table && entry.index == match.index;
			});
			if (cached == remembered_slots.end() && written != match.original)
			{
				// Allocate the cache entry before changing the slot.
				remembered_slots.push_back(match);
				cached = remembered_slots.end() - 1;
			}
			DWORD protection = 0;
			if (!VirtualProtect(&slot, sizeof(slot), PAGE_READWRITE, &protection))
			{
				if (cached != remembered_slots.end() && previous == match.original) remembered_slots.erase(cached);
				return nullptr;
			}
			const auto observed = InterlockedCompareExchangePointer(reinterpret_cast<void* volatile*>(&slot), replacement,
			                                                     reinterpret_cast<void*>(previous));
			VirtualProtect(&slot, sizeof(slot), protection, &protection);
			if (cached != remembered_slots.end())
			{
				if (observed != reinterpret_cast<void*>(previous) || written == match.original) remembered_slots.erase(cached);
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
		bool has_single_thunk = false;
		for (auto* import = imports; import->Name; ++import)
		{
			if (_stricmp(reinterpret_cast<const char*>(base + import->Name), dll) != 0)
			{
				continue;
			}
			if (!import->OriginalFirstThunk)
			{
				has_single_thunk = true;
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
		if (allow_single_thunk && has_single_thunk)
			return hook_single_thunk(base, nt->OptionalHeader.SizeOfImage, imports, dll, function, ordinal, replacement);
		return nullptr;
	}
}
