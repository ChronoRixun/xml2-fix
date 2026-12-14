#include "options_menu.hpp"
#include "display.hpp"
#include "ini.hpp"
#include "log.hpp"
#include "centered_ui_trace.hpp"
#include "options_menu_rules.hpp"
#include "options_pad_rules.hpp"

#include <Windows.h>

#include <algorithm>
#include <array>
#include <cstdint>
#include <cstring>
#include <string>
#include <vector>

namespace options_menu
{
	namespace
	{
		using namespace options_menu_rules;

		std::uint8_t* base = nullptr; // XMen2.exe
		bool patched = false;
		constexpr char toggle_png[] = "texs\\toggle.png"; // the FSAA row's texture; the loader doesn't keep the pointer, but this lives as long as the DLL anyway

		// The game's functions. `this` travels in ecx (__thiscall); __fastcall with an unused edx
		// parameter calls them the same way: ecx, then the stack, and the callee cleans up.
		using operator_new_t = void*(__cdecl*)(std::size_t);
		using cycle_ctor_t = void*(__fastcall*)(void* self, void* edx, void* window, int id, const char* png);
		using label_ctor_t = void*(__fastcall*)(void* self, void* edx, void* window, int id);
		using set_rect_t = void(__fastcall*)(void* self, void* edx, int x, int y, int w, int h);
		using add_option_t = void(__fastcall*)(void* self, void* edx, int index, const char* text);
		using option_rect_t = void(__fastcall*)(void* self, void* edx, int x, int y, int w, int h, int style);
		using set_selection_t = void(__fastcall*)(void* self, void* edx, int index);
		using register_nav_t = void(__fastcall*)(void* window, void* edx, nav_record* record);
		using find_item_t = void*(__fastcall*)(void* window, void* edx, int id);
		using set_all_anim_t = void(__fastcall*)(void* window, void* edx, int slot);
		using plain_t = void(__cdecl*)();
		using sound_system_t = void*(__cdecl*)();
		using set_int_t = void(__fastcall*)(void* self, void* edx, int value);
		using set_dword_t = void(__fastcall*)(void* self, void* edx, DWORD value);
		using set_text_t = void(__fastcall*)(void* self, void* edx, const char* text);

		template <typename T>
		T game_function(const DWORD rva)
		{
			return reinterpret_cast<T>(base + rva);
		}

		template <typename T>
		T& field(void* object, const std::size_t offset)
		{
			return *reinterpret_cast<T*>(static_cast<std::uint8_t*>(object) + offset);
		}

		template <typename T>
		T method(void* object, const std::size_t vtable_offset)
		{
			return *reinterpret_cast<T*>(*static_cast<std::uint8_t**>(object) + vtable_offset);
		}

		void* current_panel()
		{
			return *reinterpret_cast<void**>(base + game::panel_pointer);
		}

		void* find_item(void* panel, const int id)
		{
			return game_function<find_item_t>(game::find_item)(panel, nullptr, id);
		}

		void set_text(void* item, const char* text)
		{
			method<set_text_t>(item, game::vtable_set_text)(item, nullptr, text);
		}

		void set_colour(void* item, const DWORD argb)
		{
			method<set_dword_t>(item, game::vtable_set_colour)(item, nullptr, argb);
		}

		void set_style(void* item, const int style)
		{
			method<set_int_t>(item, game::vtable_set_style)(item, nullptr, style);
		}

		void set_visible(void* item, const bool visible)
		{
			method<set_int_t>(item, game::vtable_set_visible)(item, nullptr, visible ? 1 : 0);
		}

		void set_rect(void* item, const int x, const int y, const int w, const int h)
		{
			game_function<set_rect_t>(game::set_rect)(item, nullptr, x, y, w, h);
		}

		// CMenuSebas's input method tail-jumps here after its native input gate.
		constexpr DWORD input_jump = 0x1d1ea8, panel_input = 0x219070;
		constexpr DWORD pad_value = 0x227650, capturing_key = 0x225800;
		constexpr std::array<DWORD, 4> popup_pointers{0x66ad3c, 0x66ad40, 0x66ad38, 0x66ad44};
		options_pad_rules::bridge pad_keys;

		void* input_owner(void* panel)
		{
			if (!panel) return nullptr;
			for (DWORD rva : popup_pointers)
				if (void* popup = *game_function<void**>(rva)) return popup;
			return field<int>(panel, options_pad_rules::panel_result) == 0 ? panel : nullptr;
		}

		void __cdecl dispatch_panel_input()
		{
			using namespace options_pad_rules;
			using namespace pad_prompts_rules;
			void* panel = current_panel();
			const void* owner = input_owner(panel);
			auto* input = *game_function<std::uint8_t**>(input_pointer - image_base);
			const std::uint8_t* map = nullptr;
			if (owner && input)
			{
				void* capture = find_item(panel, capture_item_id);
				const bool rebinding = capture && game_function<int(__fastcall*)(void*, void*)>(capturing_key)(capture, nullptr);
				if (!rebinding)
				{
					const auto* configuration = field<const std::uint8_t*>(input, active_configuration);
					if (configuration) map = configuration + map_in_configuration;
				}
			}
			const bool injected = pad_keys.dispatch(owner, input, map,
				[](const std::uint8_t* state, int pad, std::uint32_t control) {
					using pad_value_t = float(__fastcall*)(const void*, void*, int, std::uint32_t);
					return game_function<pad_value_t>(pad_value)(state, nullptr, pad, control) > 0.5f;
				},
				[] { game_function<plain_t>(panel_input)(); });
			// A native key or mouse action can open or close a popup while the pad button is down.
			if (current_panel() != panel || input_owner(panel) != owner) pad_keys = {};
			static bool logged = false;
			if (injected && !logged)
			{
				logged = true;
				logger::write("options: Advanced Options maps pad Accept and Back to Enter and Escape");
			}
		}

		void play_sound(const int which)
		{
			if (void* system = game_function<sound_system_t>(game::sound_system)())
			{
				method<set_int_t>(system, game::vtable_play_sound)(system, nullptr, which);
			}
		}

		anim_slot& slot_of(void* item, const int slot)
		{
			return *reinterpret_cast<anim_slot*>(static_cast<std::uint8_t*>(item) + game::item_anim_slots + static_cast<std::size_t>(slot) * sizeof(anim_slot));
		}

		// The panel that is open, with the rows the fix added to it.
		struct open_panel
		{
			void* panel = nullptr;
			void* bar = nullptr;                  // the toggle.png highlight bar (the FSAA row's callback userdata)
			panel_choices shown;                  // what the rows offered and showed when the panel opened
			std::array<bool, row_count> present{}; // which of the rows' keys xml2-fix.ini had then
			std::string resolution;               // native setting when this panel opened
            bool msaa_created=false;
            std::uint64_t msaa_revision=~std::uint64_t(0);
            int pending_fsaa=-1;
			bool reverted = false;                // "Revert to default" ran since
		};
		open_panel current;

		std::string native_resolution()
		{
			const auto* text = reinterpret_cast<const char*>(base + game::resolution_setting);
			const auto* end = static_cast<const char*>(std::memchr(text, 0, 12));
			return end ? std::string(text, end) : std::string();
		}

		std::wstring ini_path()
		{
			return (logger::module_dir() / L"xml2-fix.ini").wstring();
		}

		// The rows' keys that are set, by the fix's one ini rule (ini_rules.hpp): "Mode=   ; later" isn't.
		std::array<bool, row_count> keys_present()
		{
			std::array<bool, row_count> present{};
			for (std::size_t i = 0; i < present.size(); ++i)
			{
				present[i] = ini::text(L"Display", row_keys[i]).has_value();
			}
			return present;
		}

		const char* text_of(const row which, const int index)
		{
			const auto& texts = current.shown.rows[static_cast<std::size_t>(which)].texts;
			return index >= 0 && index < static_cast<int>(texts.size()) ? texts[static_cast<std::size_t>(index)].c_str() : "?";
		}

		// What the rows show now.
		std::array<int, row_count> selection_now(void* panel)
		{
			auto result = current.shown.selected();
			for (int i = 0; i < row_count; ++i)
			{
				if (void* item = find_item(panel, item_id(static_cast<row>(i))))
				{
					result[static_cast<std::size_t>(i)] = field<int>(item, game::cycle_selected);
				}
			}
			return result;
		}

		void update_status(void* panel)
		{
			if (!panel || panel != current.panel)
			{
				return;
			}
			const auto selected = selection_now(panel);
			if (void* status = find_item(panel, status_item_id))
			{
				const auto changes = ini_changes(current.shown, selected, current.present, current.reverted);
				const bool vsync_waits = changes_row(changes, row::vsync) && !display_rules::manages_window(display::current_options().window_mode);
				set_text(status, status_text(changes_row(changes, row::mode), vsync_waits).c_str());
			}
			if (void* warning = find_item(panel, frame_rate_warning_item_id))
				set_text(warning, frame_rate_warning(text_of(row::frame_rate, selected[static_cast<std::size_t>(row::frame_rate)])));
		}

        void update_msaa(void* panel) {
            if(!panel || panel!=current.panel || panel!=current_panel() || !current.msaa_created) return;
            const auto snapshot=display::applied_snapshot(); // lock released before calling native widgets
            void* fsaa=find_item(panel,fsaa_item_id);
            const int pending=fsaa ? field<int>(fsaa,game::cycle_selected) : -1;
            if(current.msaa_revision==snapshot.observation_revision && pending==current.pending_fsaa) return;
            current.msaa_revision=snapshot.observation_revision; current.pending_fsaa=pending;
            if(void* label=find_item(panel,msaa_item_id)) set_text(label,display::msaa_status(snapshot).c_str());
        }
        bool __fastcall draw_panel(void* panel,void*) {
            centered_ui_trace::record(centered_ui_trace::owner::bxig,centered_ui_trace::boundary::render,reinterpret_cast<std::uintptr_t>(panel));
            update_msaa(panel);
            return game_function<bool(__fastcall*)(void*,void*)>(msaa_draw_site.target_rva)(panel,nullptr);
        }

		// ---- The highlight bar --------------------------------------------------------------------
		// The game's own highlight function (FUN_00617f10) knows only its rows (slots 2/3/4), so ours
		// runs in the bar's free slot 5, doing what the game's does: on its first frame it hides the
		// Resolution row's selection image, greys every row and whitens the target, then slides the
		// bar there in 0.05 s (at once when the bar is still off-screen, y >= 481).

		int __cdecl highlight_animation(void* bar, const float dt)
		{
			anim_slot& anim = slot_of(bar, highlight_slot);
			void* panel = current_panel();
			if (anim.elapsed == 0.0f && panel)
			{
				anim.start_x = field<int>(bar, game::item_virtual_x);
				anim.start_y = field<int>(bar, game::item_virtual_x + 4);
				if (void* selected = find_item(panel, selected_image_id))
				{
					set_visible(selected, false);
				}
				for (const int id : {resolution_label_id, fsaa_item_id})
				{
					if (void* item = find_item(panel, id))
					{
						set_colour(item, colour_idle);
					}
				}
				for (int i = 0; i < row_count; ++i)
				{
					if (void* item = find_item(panel, item_id(static_cast<row>(i))))
					{
						set_colour(item, item == anim.target_item ? colour_selected : colour_idle);
					}
				}
			}
			anim.elapsed += dt;
			float t = 1.0f;
			if (anim.duration > 0.0f && anim.start_y < 481)
			{
				t = std::min(1.0f, anim.elapsed / anim.duration);
			}
			set_rect(bar, interpolate(anim.start_x, anim.target_x, t), interpolate(anim.start_y, anim.target_y, t), field<int>(bar, game::item_virtual_x + 8),
			         field<int>(bar, game::item_virtual_x + 12));
			return t < 1.0f ? 1 : 0;
		}

		// Sends the bar to one of our rows; true when it starts moving (the hover sound plays then).
		bool highlight(void* bar, void* item, const int row_index)
		{
			int& slot = field<int>(bar, game::item_anim_current);
			if (slot == 0 || slot == 1)
			{
				return false; // the panel is sliding in or out; the game's rows don't take the highlight then either
			}
			anim_slot& anim = slot_of(bar, highlight_slot);
			const bool already_there = anim.target_item == item && (slot == highlight_slot || field<int>(bar, game::item_virtual_x + 4) == highlight_y(row_index));
			if (already_there)
			{
				return false;
			}
			anim.function = &highlight_animation;
			anim.target_x = highlight_x;
			anim.target_y = highlight_y(row_index);
			anim.delay = 0.0f;
			anim.duration = highlight_seconds;
			anim.elapsed = 0.0f;
			anim.target_item = item;
			anim.unused = 0;
			anim.slot = highlight_slot;
			field<int>(bar, game::item_anim_current + 4) = slot;
			slot = highlight_slot;
			return true;
		}

		// ---- The rows' callback (event 1/2 value changed, 3 focus or hover, 4 lost) --------------------

		void __cdecl row_callback(void* item, const int event, void* bar)
		{
			const auto which = row_for_item_id(field<int>(item, game::item_id));
			if (!which)
			{
				return;
			}
			switch (event)
			{
			case game::event_changed:
			{
				void* panel = current_panel();
				if (panel)
				{
					field<std::uint8_t>(panel, game::panel_dirty) = 1; // Back now asks before discarding
				}
				play_sound(game::sound_click);
				update_status(panel);
				logger::write("options: %s -> %s", row_labels[static_cast<std::size_t>(*which)], text_of(*which, field<int>(item, game::cycle_selected)));
				break;
			}
			case game::event_focus:
				if (bar && highlight(bar, item, static_cast<int>(*which)))
				{
					play_sound(game::sound_hover);
				}
				set_colour(item, colour_selected);
				break;
			case game::event_blur:
				set_colour(item, colour_idle);
				break;
			default:
				break;
			}
		}

		// ---- Hook A: the builder's last call, with ecx = the panel and the pushed slot 0 -------------------

		void build_rows(void* panel, const int slot)
		{
			current = {};
			if (slot != 0 || !panel || panel != current_panel())
			{
				logger::write("options: the panel builder finished unexpectedly (slot %d, panel %p, the game's %p) - rows not added", slot, panel, current_panel());
				return;
			}
			void* fsaa = find_item(panel, fsaa_item_id);
			void* accept = find_item(panel, accept_item_id);
			if (!fsaa || !accept)
			{
				logger::write("options: the panel has no FSAA row or Accept button (%p, %p) - rows not added", fsaa, accept);
				return;
			}
			void* bar = field<void*>(fsaa, game::item_callback + 4);

			const auto opts = display::read_ini_options();
			current.shown = choices_for(opts, display::desktop_refresh_rate());
			current.present = keys_present();
			current.resolution = native_resolution();

			const auto op_new = game_function<operator_new_t>(game::operator_new);
			const auto cycle_ctor = game_function<cycle_ctor_t>(game::cycle_ctor);
			const auto add_option = game_function<add_option_t>(game::add_option);
			const auto option_rect = game_function<option_rect_t>(game::option_rect);
			const auto set_selection = game_function<set_selection_t>(game::set_selection);

			std::array<void*, row_count> items{};
			for (int i = 0; i < row_count; ++i)
			{
				const auto index = static_cast<std::size_t>(i);
				void* cycle = op_new(game::cycle_size);
				if (!cycle)
				{
					logger::write("options: out of memory building row %d - the rows so far stay, without keyboard links", i);
					return;
				}
				cycle_ctor(cycle, nullptr, panel, item_id(static_cast<row>(i)), toggle_png); // registers itself with the panel
				set_rect(cycle, row_x, row_y(i), row_w, row_h);
				set_text(cycle, row_labels[index]);
				set_style(cycle, label_style);
				const auto& offered = current.shown.rows[index];
				for (std::size_t k = 0; k < offered.texts.size() && k < cycle_max_options; ++k)
				{
					add_option(cycle, nullptr, static_cast<int>(k), offered.texts[k].c_str());
				}
				option_rect(cycle, nullptr, value_x, row_y(i), value_w, value_h, value_style);
				field<void*>(cycle, game::item_callback) = reinterpret_cast<void*>(&row_callback);
				field<void*>(cycle, game::item_callback + 4) = bar;
				set_selection(cycle, nullptr, offered.selected); // fires event 1, which the callback ignores
				std::memcpy(&slot_of(cycle, 0), &slot_of(fsaa, 0), 2 * sizeof(anim_slot)); // the panel's enter and exit slides, as every row has them
				field<int>(cycle, game::item_anim_current) = -1;
				items[index] = cycle;
			}

			for (const auto& [id, y] : {std::pair{status_item_id, status_y},
			                           std::pair{frame_rate_warning_item_id, frame_rate_warning_y}})
			{
				if (void* label = op_new(game::label_size))
				{
					game_function<label_ctor_t>(game::label_ctor)(label, nullptr, panel, id);
					set_rect(label, status_x, y, status_w, status_h);
					set_text(label, "");
					set_style(label, status_style);
					set_colour(label, colour_idle);
					std::memcpy(&slot_of(label, 0), &slot_of(fsaa, 0), 2 * sizeof(anim_slot));
					field<int>(label, game::item_anim_current) = -1;
				}
			}

            if(display::remastered_enabled()) {
                if(find_item(panel,msaa_item_id)) logger::write("options: MSAA label id 0x4e already owned; skipping");
                else if(void* label=op_new(game::label_size)) {
                    game_function<label_ctor_t>(game::label_ctor)(label,nullptr,panel,msaa_item_id);
                    set_rect(label,status_x,msaa_y,status_w,status_h);
                    set_style(label,status_style); set_colour(label,colour_idle);
                    std::memcpy(&slot_of(label,0),&slot_of(fsaa,0),2*sizeof(anim_slot));
                    field<int>(label,game::item_anim_current)=-1;
                    current.msaa_created=true;
                }
            }

			// Keyboard navigation: FSAA > our rows > Accept. The window frees the records with operator delete.
			const auto register_nav = game_function<register_nav_t>(game::register_nav);
			int registered = 0;
			for (int i = 0; i < row_count; ++i)
			{
				auto* record = static_cast<nav_record*>(op_new(sizeof(nav_record)));
				if (!record)
				{
					break;
				}
				const auto index = static_cast<std::size_t>(i);
				*record = row_record(items[index], i == 0 ? fsaa : items[index - 1], i == row_count - 1 ? accept : items[index + 1]);
				register_nav(panel, nullptr, record);
				++registered;
			}
			const int relinked = relink(field<nav_record**>(panel, game::window_nav_records), field<int>(panel, game::window_nav_count), fsaa, accept, items[0],
			                            items[row_count - 1]);

			current.panel = panel;
			current.bar = bar;
			update_status(panel);
            update_msaa(panel);
			logger::write("options: rows added to Advanced Options - Display mode %s, Frame rate %s, VSync %s, Run in background %s (%d navigation records, %d relinked%s)",
			              text_of(row::mode, current.shown.rows[0].selected), text_of(row::frame_rate, current.shown.rows[1].selected),
			              text_of(row::vsync, current.shown.rows[2].selected), text_of(row::background, current.shown.rows[3].selected), registered, relinked,
			              bar ? "" : "; no highlight bar found");
		}

		void __fastcall finish_panel(void* panel, void* /*edx*/, const int slot)
		{
			if(centered_ui_trace::enabled() && panel) centered_ui_trace::record(centered_ui_trace::owner::bxig,
                centered_ui_trace::boundary::layout,reinterpret_cast<std::uintptr_t>(panel),unsigned(slot),
                {field<float>(panel,0x38),field<float>(panel,0x3c),field<float>(panel,0x40),0});
			build_rows(panel, slot);
			game_function<set_all_anim_t>(game::set_all_anim)(panel, nullptr, slot); // the enter animation, as the builder meant to
		}

		// ---- Hooks B, C, D: the close function's save, cancel and revert calls ----------------------------

		// A removed key (no value) means the game's own behaviour again.
		void apply_live(const ini_change& change)
		{
			const std::string value = change.value.value_or("");
			switch (change.which)
			{
			case row::mode:
				logger::write("options: display mode %s applies after a restart", change.value ? value.c_str() : "as the game has it (exclusive fullscreen)");
				break;
			case row::frame_rate:
				if (const auto cap = frame_rate_rules::parse_frame_rate(value)) // "" -> the game's own cap
				{
					display::set_frame_rate(*cap);
				}
				break;
			case row::vsync:
			{
				const std::optional<bool> on = change.value ? std::optional<bool>(value == "1") : std::nullopt;
				if (!display::set_vsync(on))
				{
					logger::write("options: VSync %s applies when the device is next created (a restart)", !on ? "as the engine has it" : *on ? "on" : "off");
				}
				break;
			}
			case row::background:
				display::set_run_in_background(!change.value || value == "1"); // no key = on
				break;
			}
		}

		bool save_resolution()
		{
			const auto chosen = native_resolution();
			if (chosen == current.resolution) return false;
			// This is the stock table's numeric WxH value, never UI/remote text.
			unsigned width = 0, height = 0; bool second = false;
			for (const char c : chosen) {
				if (c == 'x' && !second && width) { second = true; continue; }
				if (c < '0' || c > '9') return false;
				auto& number = second ? height : width;
				number = number * 10 + unsigned(c - '0');
				if (number > 16384) return false;
			}
			if (!second || width < 640 || height < 480) return false;
			const auto path = ini_path();
			const auto w = std::to_wstring(width), h = std::to_wstring(height);
			if (!WritePrivateProfileStringW(L"Display", L"Width", w.c_str(), path.c_str()) ||
			    !WritePrivateProfileStringW(L"Display", L"Height", h.c_str(), path.c_str())) {
				logger::write("options: ERROR: couldn't persist accepted resolution %s (error %lu)", chosen.c_str(), GetLastError());
				return true; // changed but failed: never claim that the INI was untouched
			}
			display::set_resolution(width, height);
			logger::write("options: accepted resolution %s saved to [Display] Width/Height and native settings; applies after restart", chosen.c_str());
			return true;
		}

		void __cdecl on_save()
		{
			game_function<plain_t>(game::save_settings)();
			void* panel = current_panel();
			if (!panel || panel != current.panel)
			{
				logger::write("options: accepted, but the rows aren't in this panel - xml2-fix.ini untouched");
				return;
			}
			const bool resolution_changed = save_resolution();
			const auto changes = ini_changes(current.shown, selection_now(panel), current.present, current.reverted);
			if (changes.empty())
			{
				if (!resolution_changed) logger::write("options: accepted - no display row changed, xml2-fix.ini untouched");
				return;
			}
			const auto ini = ini_path();
			for (const auto& change : changes)
			{
				if (!change.value)
				{
					// The stock value: the key goes, the rest of the file stays.
					if (WritePrivateProfileStringW(L"Display", change.key, nullptr, ini.c_str()))
					{
						logger::write("options: [Display] %ls removed from xml2-fix.ini (the game's own behaviour)", change.key);
					}
					else
					{
						logger::write("options: ERROR: couldn't remove [Display] %ls from xml2-fix.ini (error %lu)", change.key, GetLastError());
					}
				}
				else
				{
					const std::wstring value(change.value->begin(), change.value->end());
					if (WritePrivateProfileStringW(L"Display", change.key, value.c_str(), ini.c_str()))
					{
						logger::write("options: [Display] %ls=%s written to xml2-fix.ini", change.key, change.value->c_str());
					}
					else
					{
						logger::write("options: ERROR: couldn't write [Display] %ls=%s to xml2-fix.ini (error %lu)", change.key, change.value->c_str(), GetLastError());
					}
				}
				apply_live(change);
			}
		}

		void __cdecl on_cancel()
		{
			game_function<plain_t>(game::load_settings)();
			if (current.panel && current.panel == current_panel())
			{
				logger::write("options: cancelled - xml2-fix.ini untouched");
			}
		}

		void __cdecl on_revert()
		{
			game_function<plain_t>(game::load_defaults)();
			void* panel = current_panel();
			if (!panel || panel != current.panel)
			{
				return;
			}
			const auto defaults = default_selection(current.shown);
			const auto set_selection = game_function<set_selection_t>(game::set_selection);
			for (int i = 0; i < row_count; ++i)
			{
				if (void* item = find_item(panel, item_id(static_cast<row>(i))))
				{
					set_selection(item, nullptr, defaults[static_cast<std::size_t>(i)]);
				}
			}
			current.reverted = true;
			update_status(panel);
			logger::write("options: rows reverted to the defaults (Fullscreen, 60, VSync off, run in background on) - Accept removes their keys from xml2-fix.ini "
			              "(the game's own behaviour); Cancel keeps the file as it is");
		}

		// ---- Patching -------------------------------------------------------------------------------------

		// No C++ objects here: the read is guarded, in case this isn't XMen2.exe at all.
		bool bytes_match(const DWORD rva, const std::uint8_t* expected, const std::size_t size)
		{
			__try
			{
				return std::memcmp(base + rva, expected, size) == 0;
			}
			__except (EXCEPTION_EXECUTE_HANDLER)
			{
				return false;
			}
		}
	}

	void install_pad_bridge(const HMODULE game)
	{
		base = reinterpret_cast<std::uint8_t*>(game);
		// The target routines use fixed retail globals. Guard the jump, input entry,
		// panel and popup state reads, active configuration, and the native capture and pad-state queries.
		const auto matches = [](DWORD rva, const char* bytes, std::size_t len) {
			return bytes_match(rva, reinterpret_cast<const std::uint8_t*>(bytes), len);
		};
		if (reinterpret_cast<std::uintptr_t>(game) != pad_prompts_rules::image_base ||
		    !matches(input_jump - 10, "\xff\x92\xc0\x00\x00\x00\x84\xc0\x75\x05\xe9\xc3\x71\x04\x00\xc3", 16) ||
		    !matches(panel_input, "\xa1\xfc\xab\xa6\x00\x83\xec\x08\x85\xc0", 10) ||
		    !matches(0x219096, "\xa1\x3c\xad\xa6\x00\x85\xc0\x0f\x85\xf9\x00\x00\x00"
		                      "\xa1\x40\xad\xa6\x00\x85\xc0\x0f\x85\xec\x00\x00\x00"
		                      "\xa1\x38\xad\xa6\x00\x85\xc0\x0f\x85\xdf\x00\x00\x00"
		                      "\xa1\x44\xad\xa6\x00\x85\xc0\x0f\x85\xd2\x00\x00\x00", 52) ||
		    !matches(0x2192b4, "\x8b\x0d\x34\xad\xa6\x00\x85\xc9\x74\x0e\x83\x79\x48\x02\x74\x08", 16) ||
		    !matches(0x218f63, "\xa1\xfc\xab\xa6\x00\x53\x56\x8b\xb0\xd0\x29\x01\x00", 13) ||
		    !matches(game::find_item, "\x8b\x51\x24\x53\x56\x33\xc0\x85\xd2\x57\x7e\x18\x8b\x71\x14\x8b", 16) ||
		    !matches(capturing_key, "\x8b\x81\xc4\x01\x00\x00\x33\xd2\x85\xc0", 10) ||
		    !matches(pad_value, "\x8b\x44\x24\x08\x83\xf8\x15\x7c\x2e\x83\xf8\x31", 12))
		{
			logger::write("options: Advanced Options pad bridge skipped (retail input guard mismatch)");
			return;
		}
		auto* site = base + input_jump;
		const auto displacement = rel32(reinterpret_cast<std::uintptr_t>(site), reinterpret_cast<std::uintptr_t>(&dispatch_panel_input));
		DWORD protection = 0;
		if (!VirtualProtect(site, 5, PAGE_EXECUTE_READWRITE, &protection))
		{
			logger::write("options: Advanced Options pad bridge skipped (cannot write input jump, error %lu)", GetLastError());
			return;
		}
		std::memcpy(site + 1, &displacement, sizeof(displacement));
		FlushInstructionCache(GetCurrentProcess(), site, 5);
		VirtualProtect(site, 5, protection, &protection);
		logger::write("options: Advanced Options pad bridge installed");
	}

	void install(const HMODULE game)
	{
		base = reinterpret_cast<std::uint8_t*>(game);
		for (const auto* site : call_sites)
		{
			if (!bytes_match(site->rva, site->expected.data(), site->expected.size()))
			{
				logger::write("options: XMen2.exe doesn't have the expected code for %s (not the retail build?) - the Advanced Options panel is left as it is", site->what);
				return;
			}
		}
		for (const auto& function : game_functions)
		{
			if (!bytes_match(function.rva, function.expected.data(), function.expected.size()))
			{
				logger::write("options: XMen2.exe doesn't have the expected code for %s (not the retail build?) - the Advanced Options panel is left as it is", function.what);
				return;
			}
		}

        const bool msaa=display::remastered_enabled();
        if(msaa && (!bytes_match(msaa_draw_site.rva-10,msaa_draw_prefix.data(),msaa_draw_prefix.size()) ||
                    !bytes_match(msaa_draw_site.rva,msaa_draw_site.expected.data(),msaa_draw_site.expected.size()) ||
                    !bytes_match(msaa_draw_site.target_rva,reinterpret_cast<const std::uint8_t*>("\x8b\x01\xff\x10\xb0\x01\xc3"),7))) {
            logger::write("options: MSAA draw guard mismatch; refusing options transaction"); return;
        }
		struct replacement
		{
			const call_site* site;
			const void* function;
		};
		std::vector<replacement> replacements{{&finish_panel_site, reinterpret_cast<const void*>(&finish_panel)},
		                                               {&save_site, reinterpret_cast<const void*>(&on_save)},
		                                               {&cancel_site, reinterpret_cast<const void*>(&on_cancel)},
		                                               {&revert_site, reinterpret_cast<const void*>(&on_revert)}};
        if(msaa) replacements.push_back({&msaa_draw_site,reinterpret_cast<const void*>(&draw_panel)});
		std::vector<DWORD> protection(replacements.size());
		for (std::size_t i = 0; i < replacements.size(); ++i)
		{
			if (!VirtualProtect(base + replacements[i].site->rva, 5, PAGE_EXECUTE_READWRITE, &protection[i]))
			{
				logger::write("options: can't unprotect %s (error %lu) - the Advanced Options panel is left as it is", replacements[i].site->what, GetLastError());
				for (std::size_t j = i; j-- > 0;)
				{
					VirtualProtect(base + replacements[j].site->rva, 5, protection[j], &protection[j]);
				}
				return;
			}
		}
		// Write every site before restoring any protection: three of the four sites share a page
		// (0x61f356, 0x61f667, 0x61f8a4, 0x61f8be), so restoring the first site's protection re-locks
		// the page for the others (in game: access violation writing 0x61f8a5 at startup). The
		// protections are restored in reverse order so the page ends with its original protection.
		for (std::size_t i = 0; i < replacements.size(); ++i)
		{
			std::uint8_t* at = base + replacements[i].site->rva;
			const std::int32_t rel = rel32(reinterpret_cast<std::uintptr_t>(at), reinterpret_cast<std::uintptr_t>(replacements[i].function));
			std::memcpy(at + 1, &rel, sizeof(rel));
			FlushInstructionCache(GetCurrentProcess(), at, 5);
		}
		for (std::size_t i = replacements.size(); i-- > 0;)
		{
			VirtualProtect(base + replacements[i].site->rva, 5, protection[i], &protection[i]);
		}
		patched = true;
        if(msaa) logger::write("options: owns later renderer call 0x61939a after online menus retail guards; MSAA label enabled");
		logger::write("options: Advanced Options gets the rows Display mode, Frame rate, VSync and Run in background (four call sites patched); Accept writes the changed ones to [Display] in xml2-fix.ini");
	}

	bool installed()
	{
		return patched;
	}
}
