#pragma once

#include "pad_prompts_rules.hpp"

namespace options_pad_rules
{
	constexpr std::size_t enter_key = 0x1c, escape_key = 0x01; // DirectInput scan codes
	constexpr std::size_t active_configuration = 0x129d0; // the configuration read by 0x618f20
	constexpr std::size_t panel_result = 0x48;
	constexpr int capture_item_id = 0x0e;

	enum : unsigned { accept = 1, back = 2 };

	// BXIG converts a released key into WM_KEYUP. Overlay only a previously
	// neutral key and restore it before any other reader can sample the input.
	class key_release
	{
	public:
		key_release(std::uint8_t* input, const std::size_t key, const bool release)
		{
			using namespace pad_prompts_rules;
			if (release && !input[keyboard_now + key] && !input[keyboard_before + key])
			{
				prior_ = input + keyboard_before + key;
				*prior_ = 0x80;
			}
		}
		~key_release() { if (prior_) *prior_ = 0; }
		key_release(const key_release&) = delete;
		key_release& operator=(const key_release&) = delete;
		explicit operator bool() const { return prior_ != nullptr; }

	private:
		std::uint8_t* prior_ = nullptr;
	};

	class bridge
	{
	public:
		template<typename Held, typename Dispatch>
		bool dispatch(const void* panel, std::uint8_t* input, const std::uint8_t* map, Held is_held, Dispatch native_input)
		{
			const unsigned releases = sample(panel, input, map, is_held);
			const key_release enter(input, enter_key, (releases & accept) != 0);
			const key_release escape(input, escape_key, (releases & back) != 0);
			native_input();
			return bool(enter) || bool(escape);
		}

	private:
		template<typename Held>
		unsigned sample(const void* panel, const std::uint8_t* input, const std::uint8_t* map, Held is_held)
		{
			using namespace pad_prompts_rules;
			const int pad = panel && input && map ? pad_of(map) : -1;
			if (pad < 0 || !(read_u32(input + pads_read) & (1u << pad)))
			{
				*this = {};
				return 0;
			}

			const auto action_held = [&](const int action) {
				for (const auto& binding : read_bindings(map, action))
				{
					if (binding.device == first_pad_device + static_cast<unsigned>(pad) &&
					    binding.control >= 1 && binding.control <= 49 &&
					    is_held(input, pad, binding.control)) return true;
				}
				return false;
			};
			const unsigned down = (action_held(action_of(4)) ? accept : 0u) |
			                      (action_held(action_of(0x15)) ? back : 0u); // MENU_ACCEPT / MENU_BACK
			const bool same_scope = panel_ == panel && map_ == map && pad_ == pad;
			const unsigned releases = same_scope ? armed_ & ~down : 0;
			// A button held when entering or changing scope must first go neutral.
			armed_ = same_scope ? down & (armed_ | ~previous_) : 0;
			previous_ = down;
			panel_ = panel;
			map_ = map;
			pad_ = pad;
			return releases;
		}

		const void* panel_ = nullptr;
		const std::uint8_t* map_ = nullptr;
		int pad_ = -1;
		unsigned armed_ = 0, previous_ = 0;
	};
}
