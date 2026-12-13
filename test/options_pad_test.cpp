#include "options_pad_rules.hpp"

#include <array>
#include <cstdio>
#include <cstring>

namespace
{
	using namespace pad_prompts_rules;
	using namespace options_pad_rules;

	int checks = 0;
	int failures = 0;

	void check(bool result, const char* message)
	{
		++checks;
		if (result) return;
		++failures;
		std::printf("FAIL %s\n", message);
	}

	void put(std::uint8_t* where, std::uint32_t value) { std::memcpy(where, &value, sizeof(value)); }

	struct fixture
	{
		std::array<std::uint8_t, input_size> input{};
		std::array<std::uint8_t, map_pad_device + 4> map{};
		std::uint8_t panel{}, popup{};
		const void* owner = &panel;
		bridge keys;

		fixture()
		{
			put(input.data() + pads_read, 0b11);
			put(map.data(), 32);
			put(map.data() + map_pad_device, 4);
			bind(4, 4, 22); // Active player's pad is index 1; bottom face button.
			bind(5, 4, 23);
		}

		void bind(int action, std::uint32_t device, std::uint32_t control)
		{
			auto* binding = map.data() + map_records + action * slot_count * record_size;
			put(binding, device);
			put(binding + 4, control);
		}

		void button(int pad, int index, bool held)
		{
			input[pad_now + pad_stride * pad + pad_buttons + index] = held ? 0x80 : 0;
		}

		unsigned dispatch(bool active = true)
		{
			unsigned called = 0;
			unsigned released = 0;
			keys.dispatch(active ? owner : nullptr, input.data(), map.data(),
				[](const std::uint8_t* input, int pad, std::uint32_t control) {
					return control >= 21 && input[pad_now + pad_stride * pad + pad_buttons + control - 21] != 0;
				},
				[&] {
					++called;
					for (const auto key : {enter_key, escape_key})
						if (input[keyboard_before + key] && !input[keyboard_now + key])
							released |= key == enter_key ? 1 : 2;
				});
			check(called == 1, "the native input handler runs once");
			return released;
		}
	};
}

int main()
{
	fixture f;
	f.button(1, 1, true);
	check(f.dispatch() == 0, "the press used to enter the panel is ignored");
	f.button(1, 1, false);
	check(f.dispatch() == 0, "holding Accept on entry does not activate a row on release");
	f.button(0, 1, true);
	check(f.dispatch() == 0, "another player's press is ignored");
	f.button(0, 1, false);
	check(f.dispatch() == 0, "another player's release is ignored");

	f.button(1, 1, true);
	check(f.dispatch() == 0 && f.dispatch() == 0, "holding Accept does not repeat");
	f.button(1, 1, false);
	check(f.dispatch() == 1, "active pad Accept releases Enter");
	check(f.input[keyboard_before + enter_key] == 0 && f.input[keyboard_now + enter_key] == 0,
	      "the prompt tracker and other screens see the original keyboard state");
	check(f.dispatch() == 0, "same released button produces no second key");

	f.bind(5, 4, 24);
	f.button(1, 3, true);
	check(f.dispatch() == 0, "remapped Back press is held");
	f.button(1, 3, false);
	check(f.dispatch() == 2 && f.input[keyboard_before + escape_key] == 0, "remapped Back releases Escape");

	f.button(1, 1, true);
	f.dispatch();
	f.button(1, 1, false);
	f.input[keyboard_now + enter_key] = 0x80;
	check(f.dispatch() == 0 && f.input[keyboard_now + enter_key] == 0x80, "a real held Enter stays held");
	f.input[keyboard_now + enter_key] = 0;
	f.input[keyboard_before + enter_key] = 0x80;
	check(f.dispatch() == 1 && f.input[keyboard_before + enter_key] == 0x80, "a real Enter release passes through");
	f.input[keyboard_before + enter_key] = 0;

	f.button(1, 1, true);
	f.dispatch();
	f.button(1, 1, false);
	check(f.dispatch(false) == 0 && f.dispatch() == 0, "leaving the panel drops a pending pad release");

	f.button(1, 3, true);
	f.dispatch();
	put(f.input.data() + pads_read, 1);
	f.button(1, 3, false);
	check(f.dispatch() == 0, "losing the active pad does not send Escape");
	put(f.input.data() + pads_read, 3);
	check(f.dispatch() == 0, "reconnection does not replay a pad release");

	f.button(1, 1, true);
	f.dispatch();
	f.owner = &f.popup;
	f.button(1, 1, false);
	check(f.dispatch() == 0, "a press in the panel cannot accept a popup on release");
	f.button(1, 1, true);
	f.dispatch();
	f.button(1, 1, false);
	check(f.dispatch() == 1, "a fresh Accept works in the popup");
	f.button(1, 3, true);
	f.dispatch();
	f.owner = &f.panel;
	f.button(1, 3, false);
	check(f.dispatch() == 0, "a press in the popup cannot leave the panel on release");

	std::printf("Advanced Options: %d checks, %d failures\n", checks, failures);
	return failures ? 1 : 0;
}
