#pragma once
#include "patch_transaction.hpp"
#include <optional>

namespace hud_mouse_buttons
{
	inline constexpr patch_transaction::address retail_base = 0x400000;

	enum class status { disabled, invalid_value, installed, skipped, unsafe };
	struct result { status state; std::string reason; };

	// The production installer requires the retail base. Rebasing this plan lets
	// the host tests exercise the same transaction on their own memory.
	inline patch_transaction::contribution plan(patch_transaction::address base)
	{
		using namespace patch_transaction;
		const auto at = [base](address va) { return base + (va - retail_base); };
		contribution c;
		c.owner = "HUD mouse buttons";
		c.guards = {
			{at(0x5fc419), bytes_of("8b1510a0a000"), "PDA texture operand"},
			{at(0x5fc62e), bytes_of("8b08526a0050ff91f4000000a198a0a0008b086a1c8d942434010000526a026a0550"
			                        "ff91200100008b1514a0a000"), "PDA texture bind, draw and next texture load"},
			{at(0x5fc65c), bytes_of("a198a0a0008b08526a0050ff91f4000000a198a0a0008b086a1c8d9424c4000000"
			                        "526a026a0550ff9120010000a1989fa00083f803"), "X-Men texture bind, draw and hover read"},
			{at(0x5fa4ad), bytes_of("ddd8d9442414d81d0ca1a000dfe0f6c401757bd9050ca1a000d805fc3f6800d85c2414"
			                        "dfe0f6c4417564db05f89fa000d81514a1a000dfe0f6c4057a4fd90514a1a000d825fc3f6800"
			                        "d9c9ded9dfe0f6c401753a81fb01020000c705989fa000010000000f85d80100008b1520396f00"
			                        "c682a09fa00001c70495549fa00013000000c644241301e9ed010000ddd8"
			                        "d9442414d81d24a1a000dfe0f6c401757bd90524a1a000d805fc3f6800d85c2414dfe0f6c441"
			                        "7564db05f89fa000d8152ca1a000dfe0f6c4057a4fd9052ca1a000d825fc3f6800d9c9ded9"
			                        "dfe0f6c401753a81fb01020000c705989fa000020000000f854c0100008b1520396f00c682"
			                        "a09fa00001c70495549fa00012000000c644241301e961010000ddd88b3d989fa00033f6bd0c000000"),
			 "both HUD rectangles, hover/action writes and normal miss continuation"},
		};
		// Skip each complete stdcall submission, including its argument pushes.
		// The rectangle miss starts past both x87 cleanup paths.
		c.writes = {
			relocation(at(0x5fc63a), "e9", true, at(0x5fc656), 0, "skip PDA draw"),
			relocation(at(0x5fc66d), "e9", true, at(0x5fc689), 0, "skip X-Men draw"),
			relocation(at(0x5fa4af), "e9", true, at(0x5fa5c7), 5, "skip both mouse hit regions"),
		};
		return c;
	}

	inline result apply(patch_transaction::address base, std::optional<std::string_view> value,
	                    const patch_transaction::hooks* test_hooks = nullptr)
	{
		using namespace patch_transaction;
		if (!value || *value == "0") return {status::disabled, {}};
		if (*value != "1") return {status::invalid_value, "HideHudMouseButtons must be 0 or 1"};

		transaction tx;
		tx.add(plan(base));
		const auto applied = tx.commit(test_hooks);
		if (applied == outcome::committed) return {status::installed, {}};
		return {applied == outcome::rollback_failed ? status::unsafe : status::skipped,
		        std::string(name(applied)) + " at " + tx.report()};
	}
}
