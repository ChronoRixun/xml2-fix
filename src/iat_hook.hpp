#pragma once

#include <Windows.h>

namespace iat_hook
{
	enum class table_form { name_table, single_thunk, mixed };
	using table_reporter = void (*)(HMODULE, table_form, bool single_thunk_enabled);

	// Set once at startup before installing hooks.
	void configure(bool single_thunk_enabled, table_reporter report = nullptr);

	// Points `module`'s import of `function` (by name, or by `ordinal` when non-zero) from `dll`
	// at `replacement`. Returns the previous target, or nullptr if no slot can be matched and patched.
	void* hook(HMODULE module, const char* dll, const char* function, WORD ordinal, void* replacement);
}
