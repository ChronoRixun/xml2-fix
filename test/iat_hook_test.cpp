#include "iat_hook.hpp"

#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace
{
	constexpr DWORD image_size = 0x1000;
	constexpr DWORD imports_rva = 0x200;
	constexpr DWORD dll_rva = 0x300;
	constexpr DWORD names_rva = 0x400;
	constexpr DWORD iat_rva = 0x500;
	constexpr DWORD import_name_rva = 0x600;

	struct image
	{
		std::byte* base = static_cast<std::byte*>(VirtualAlloc(nullptr, image_size, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE));

		template<typename T>
		T* at(DWORD rva) const { return reinterpret_cast<T*>(base + rva); }

		image(const char* dll, const char* name, WORD ordinal, FARPROC address, bool single_thunk)
		{
			if (!base) std::abort();
			auto& dos = *at<IMAGE_DOS_HEADER>(0);
			dos.e_magic = IMAGE_DOS_SIGNATURE;
			dos.e_lfanew = 0x80;
			auto& nt = *at<IMAGE_NT_HEADERS>(dos.e_lfanew);
			nt.Signature = IMAGE_NT_SIGNATURE;
			nt.OptionalHeader.Magic = IMAGE_NT_OPTIONAL_HDR_MAGIC;
			nt.OptionalHeader.SizeOfImage = image_size;
			nt.OptionalHeader.NumberOfRvaAndSizes = IMAGE_NUMBEROF_DIRECTORY_ENTRIES;
			nt.OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_IMPORT] = {imports_rva, 2 * sizeof(IMAGE_IMPORT_DESCRIPTOR)};
			auto& import = *at<IMAGE_IMPORT_DESCRIPTOR>(imports_rva);
			import.Name = dll_rva;
			import.OriginalFirstThunk = single_thunk ? 0 : names_rva;
			import.FirstThunk = iat_rva;
			std::strcpy(at<char>(dll_rva), dll);
			if (name)
			{
				std::strcpy(at<IMAGE_IMPORT_BY_NAME>(import_name_rva)->Name, name);
				at<IMAGE_THUNK_DATA>(names_rva)->u1.AddressOfData = import_name_rva;
			}
			else
			{
				at<IMAGE_THUNK_DATA>(names_rva)->u1.Ordinal = IMAGE_ORDINAL_FLAG | ordinal;
			}
			slot() = reinterpret_cast<ULONG_PTR>(address);
		}

		~image() { VirtualFree(base, 0, MEM_RELEASE); }
		image(const image&) = delete;
		image& operator=(const image&) = delete;

		ULONG_PTR& slot(int index = 0) const { return at<IMAGE_THUNK_DATA>(iat_rva)[index].u1.Function; }
		HMODULE module() const { return reinterpret_cast<HMODULE>(base); }
	};

	int WINAPI first_hook() { return 1; }
	int WINAPI second_hook() { return 2; }
	int checks = 0;
	int failures = 0;

	void check(bool result, const char* what)
	{
		++checks;
		if (!result)
		{
			++failures;
			std::printf("FAIL %s\n", what);
		}
	}

	void check_chain(bool single_thunk, const char* dll, const char* name, WORD ordinal, FARPROC address)
	{
		image mapped(dll, name, ordinal, address, single_thunk);
		auto* target = reinterpret_cast<void*>(address);
		auto* first = reinterpret_cast<void*>(&first_hook);
		auto* second = reinterpret_cast<void*>(&second_hook);
		std::printf("%s, %s import\n", single_thunk ? "single-thunk" : "name table", name ? name : "ordinal");

		check(iat_hook::hook(mapped.module(), dll, name, ordinal, first) == target, "first hook returns the export");
		check(mapped.slot() == reinterpret_cast<ULONG_PTR>(first), "first hook updates the slot");
		check(iat_hook::hook(mapped.module(), dll, name, ordinal, second) == first, "second hook returns the first hook");
		check(mapped.slot() == reinterpret_cast<ULONG_PTR>(second), "second hook updates the same slot");
		check(iat_hook::hook(mapped.module(), dll, name, ordinal, first) == second, "restore the first hook");
		check(iat_hook::hook(mapped.module(), dll, name, ordinal, target) == first, "restore the export");
		check(mapped.slot() == reinterpret_cast<ULONG_PTR>(target), "slot contains the original export after both restores");
	}

	void check_single_thunk_edges(FARPROC address)
	{
		const char* dll = "KERNEL32.dll";
		const char* name = "CreateFileW";
		auto* replacement = reinterpret_cast<void*>(&first_hook);
		const auto original = reinterpret_cast<ULONG_PTR>(address);
		image mapped(dll, name, 0, address, true);

		iat_hook::configure(false);
		check(!iat_hook::hook(mapped.module(), dll, name, 0, replacement) && mapped.slot() == original,
		      "disabled fallback leaves the single-thunk import alone");
		check_chain(false, dll, name, 0, address);
		iat_hook::configure(true);

		mapped.slot(1) = original;
		check(!iat_hook::hook(mapped.module(), dll, name, 0, replacement) &&
		      mapped.slot() == original && mapped.slot(1) == original, "refuse an ambiguous address match");
		mapped.slot(1) = 0;
		mapped.slot() = reinterpret_cast<ULONG_PTR>(&second_hook);
		check(!iat_hook::hook(mapped.module(), dll, name, 0, replacement) &&
		      mapped.slot() == reinterpret_cast<ULONG_PTR>(&second_hook), "leave a foreign detour alone");
		mapped.slot() = import_name_rva;
		check(!iat_hook::hook(mapped.module(), dll, name, 0, replacement) && mapped.slot() == import_name_rva,
		      "unresolved disk IAT is not an address match");

		auto& import = *mapped.at<IMAGE_IMPORT_DESCRIPTOR>(imports_rva);
		import.TimeDateStamp = 0xffffffff;
		mapped.slot() = original;
		check(iat_hook::hook(mapped.module(), dll, name, 0, replacement) == reinterpret_cast<void*>(address),
		      "a valid bound address is matched despite binding metadata");
		mapped.slot() = reinterpret_cast<ULONG_PTR>(&second_hook);
		check(!iat_hook::hook(mapped.module(), dll, name, 0, replacement) &&
		      mapped.slot() == reinterpret_cast<ULONG_PTR>(&second_hook), "a remembered slot overwritten by another hook is left alone");
	}
}

int main()
{
	const auto kernel = GetModuleHandleA("KERNEL32.dll");
	const auto winsock = LoadLibraryExA("WS2_32.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
	const auto create_file = GetProcAddress(kernel, "CreateFileW");
	const auto acquire_srw = GetProcAddress(kernel, "AcquireSRWLockExclusive");
	const auto socket = GetProcAddress(winsock, MAKEINTRESOURCEA(23));
	if (!create_file || !acquire_srw || !socket)
	{
		std::puts("Fixture setup failed to resolve a required kernel32 or ws2_32 export");
		return 2;
	}

	check_chain(false, "KERNEL32.dll", "CreateFileW", 0, create_file);
	check_chain(false, "WS2_32.dll", nullptr, 23, socket);
	check_chain(true, "KERNEL32.dll", "CreateFileW", 0, create_file);
	// Kernel32 forwards this to the final runtime target (NTDLL on Windows 11).
	check_chain(true, "KERNEL32.dll", "AcquireSRWLockExclusive", 0, acquire_srw);
	check_chain(true, "WS2_32.dll", nullptr, 23, socket);
	check_single_thunk_edges(create_file);
	FreeLibrary(winsock);
	std::printf("IAT hook: %d checks, %d failures\n", checks, failures);
	return failures ? 1 : 0;
}
