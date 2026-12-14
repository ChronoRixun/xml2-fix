// dinput.dll replacement for X-Men Legends II (2005 PC). Every export forwards to Windows'
// own dinput.dll in the system folder.
//
// The game reads pads twice: the engine (libIGDisplay.dll) through this DLL's DirectInput 7,
// and the game's own binding code through DirectInput 8, which it loads from the system
// folder by full path. The DirectInput 8 one is caught by hooking the game's GetProcAddress.
// Both are shown a Logitech Dual Action, and the game's bindings get a console-style layout
// for it (the PC version ships keyboard-only defaults).
//
// Loading also redirects the game's GameSpy lookups to OpenSpy (or to one server of your own,
// [Online] Server) and puts the address this PC reaches the internet from first among the game's
// own ([Online] LocalIP), for online play, and, when
// xml2-fix.ini asks for it, runs the game windowed or borderless at the desktop's resolution,
// raises engine caps (the actor and resource name tables, limits.hpp), gives a mod's campaign what
// it needs (its New Game, saves, main menu, ending, forced parties, X-Men Legends 1's XP curve and its rule
// for breaking objects) and
// opens a named pipe through which tests press keys and pad buttons (on virtual pads, [Test]
// VirtualPads, when nothing is plugged in) and take screenshots without the focus. It also
// shows what the game is doing in Discord (Rich Presence, [Discord]; on unless switched off).

#include "address_space.hpp"
#include "dinput_heap_slack.hpp"
#include "balance.hpp"
#include "balance_parity.hpp"
#include "balance_parity_rules.hpp"
#include "break_rule.hpp"
#include "placement_crush.hpp"
#include "world_impact.hpp"
#include "box_harm.hpp"
#include "harm_loop_startup.hpp"
#include "harm_single_chain.hpp"
#include "world_backfaces.hpp"
#include "world_backfaces_rules.hpp"
#include "double_heal.hpp"
#include "combo_heads.hpp"
#include "control_life.hpp"
#include "xml1_capability_rules.hpp"
#include "conversations.hpp"
#include "confirmation_release.hpp"
#include "explosive_first_hit.hpp"
#include "rank_costs.hpp"
#include "death_threshold.hpp"
#include "receive_validation.hpp"
#include "npc_power.hpp"
#include "npc_semi_auto.hpp"
#include "stun_rule.hpp"
#include "shared_handlers.hpp"
#include "shared_handlers_c.hpp"
#include "pack_amount.hpp"
#include "lift_rule.hpp"
#include "lift_rule_rules.hpp"
#include "xml1_cling.hpp"
#include "xml1_rogue_decide.hpp"
#include "xml1_grab_carry.hpp"
#include "xml1_grab_carry_rules.hpp"
#include "xml1_rogue_decide_rules.hpp"
#include "xml1_cling_rules.hpp"
#include "death_switch.hpp"
#include "gameplay_agreement.hpp"
#include "gameplay_capabilities.hpp"
#include "objective_text.hpp"
#include "discord_presence.hpp"
#include "display.hpp"
#include "hud_mouse_buttons_patch.hpp"
#include "remastered_ui.hpp"
#include "no_activate.hpp"
#include "forced_teams.hpp"
#include "script_functions.hpp"
#include "script_pools.hpp"
#include "solo_mode.hpp"
#include "mold_controller.hpp"
#include "xml1_bosses.hpp"
#include "lockon_effects.hpp"
#include "multipart.hpp"
#include "xml1_turrets.hpp"
#include "game_version.hpp"
#include "gamepad_fix.hpp"
#include "pad_hotplug.hpp"
#include "input_worker.hpp"
#include "iat_hook.hpp"
#include "ini.hpp"
#include "limits.hpp"
#include "event_pool.hpp"
#include "pool_counters.hpp"
#include "effect_pools.hpp"
#include "model_pools.hpp"
#include "particle_scratch.hpp"
#include "effect_templates.hpp"
#include "primitives_per_effect.hpp"
#include "actor_pools.hpp"
#include "e4_core.hpp"
#include "e4_core_state.hpp"
#include "model_pools_rules.hpp"
#include "online_tick.hpp"
#include "frame_rate_rules.hpp"
#include "geometry_sharing.hpp"
#include "ladder_paths.hpp"
#include "log.hpp"
#include "main_menu.hpp"
#include "online_menus.hpp"
#include "classic_main_backdrop.hpp"
#include "classic_main_panels.hpp"
#include "danger_room_gate.hpp"
#include "danger_room_party.hpp"
#include "danger_room_healthbars.hpp"
#include "danger_room_prizes.hpp"
#include "resistance_display.hpp"
#include "classic_hud.hpp"
#include "codex_menu.hpp"
#include "classic_objectives.hpp"
#include "speaker_label.hpp"
#include "revival_cost.hpp"
#include "mod_loader.hpp"
#include "new_game.hpp"
#include "load_trace.hpp"
#include "plugin_scan.hpp"
#include "net_trace.hpp"
#include "gns_transport.hpp"
#include "online_room.hpp"
#include "join_in_progress.hpp"
#include "net_impair.hpp"
#include "openspy_redirect.hpp"
#include "pad_profile.hpp"
#include "pad_bindings.hpp"
#include "pad_prompts.hpp"
#include "lc_fonts.hpp"
#include "anim_enums.hpp"
#include "char_sounds.hpp"
#include "motion_pool.hpp"
#include "resident_stats.hpp"
#include "patch_transaction.hpp"
#include "entity_capacity.hpp"
#include "save_limits.hpp"
#include "native_save_layout.hpp"
#include "xml1_economy.hpp"
#include "e4_observe.hpp"
#include "postgame.hpp"
#include "review_menu.hpp"
#include "cutscene_mouse.hpp"
#include "personal_item_text.hpp"
#include "save_format.hpp"
#include "save_content_guards.hpp"
#include "save_trace.hpp"
#include "stat_help.hpp"
#include "test_input.hpp"
#include "test_mode.hpp"
#include "virtual_pad.hpp"
#include "window_title.hpp"
#include "xinput_pad.hpp"
#include "x1_leader.hpp"
#include "xtract.hpp"
#include "xp_curve.hpp"
#include "options_menu.hpp"

#define DIRECTINPUT_VERSION 0x0800
#include <Windows.h>
#include <dinput.h>

#include <cstring>
#include <cwchar>
#include <string>

namespace
{
	HMODULE system_dinput()
	{
		static const HMODULE module = []
		{
			wchar_t folder[MAX_PATH]{};
			const UINT length = GetSystemDirectoryW(folder, MAX_PATH); // SysWOW64 for this 32-bit DLL
			const auto path = std::wstring(folder, length) + L"\\dinput.dll";

			const auto loaded = LoadLibraryW(path.c_str());
			if (loaded)
			{
				logger::write("loaded %ls", path.c_str());
				// Before any export runs: its HID device list walk reads past the list (dinput_heap_slack.hpp).
				const auto slack = dinput_heap_slack::install(loaded);
				logger::write("dinput heap slack: %s - every block it allocates gets %u zeroed bytes more, so its HID list walk's read past the list's end (dinput.dll+0x1a353 in 10.0.26100.8115) reads 0 instead of a page that may not be there",
					slack.alloc && slack.realloc ? "on (LocalAlloc and LocalReAlloc imports)" : slack.alloc || slack.realloc ? "PARTIAL (one of LocalAlloc / LocalReAlloc not imported)" : "off (no LocalAlloc / LocalReAlloc import)",
					static_cast<unsigned>(dinput_heap_slack::slack));
			}
			else
			{
				logger::write("ERROR: could not load %ls (error %lu)", path.c_str(), GetLastError());
			}
			return loaded;
		}();
		return module;
	}

	template <typename T>
	T real(const char* name)
	{
		const auto module = system_dinput();
		return module ? reinterpret_cast<T>(GetProcAddress(module, name)) : nullptr;
	}

	// Once, after the first DirectInputCreateEx: how full the system dinput.dll's HID list is (dinput_heap_slack.hpp).
	void log_hid_list()
	{
		static volatile LONG logged = 0;
		if (InterlockedExchange(&logged, 1))
		{
			return;
		}
		const auto list = dinput_heap_slack::hid_list(system_dinput());
		if (!list.shape)
		{
			logger::write("dinput heap slack: this dinput.dll's HID list walk is not the one known to read past the list (nothing read)");
		}
		else if (list.count == list.capacity)
		{
			logger::write("dinput heap slack: HID list %d of %d - full, the case where the walk at dinput.dll+0x%lx reads past the list (now into the slack)",
				list.count, list.capacity, static_cast<unsigned long>(list.compare_rva));
		}
		else
		{
			logger::write("dinput heap slack: HID list %d of %d (the walk at dinput.dll+0x%lx reads past the list only when it is full)",
				list.count, list.capacity, static_cast<unsigned long>(list.compare_rva));
		}
	}

	HRESULT hooked(const HRESULT result, void** out)
	{
		if (SUCCEEDED(result) && out && *out)
		{
			gamepad_fix::hook_direct_input(*out);
		}
		return result;
	}

	// The game's own DirectInput 8.
	decltype(&DirectInput8Create) real_direct_input8_create = nullptr;

	HRESULT WINAPI game_direct_input8_create(HINSTANCE instance, DWORD version, REFIID riid, LPVOID* out, LPUNKNOWN outer)
	{
		const HRESULT result = hooked(real_direct_input8_create(instance, version, riid, out, outer), out);
		if (SUCCEEDED(result) && out && *out)
		{
			test_input::hook_direct_input8(*out); // the game's keyboard device comes from here
		}
		return result;
	}

	using get_proc_address_t = FARPROC(WINAPI*)(HMODULE, LPCSTR);
	get_proc_address_t real_get_proc_address = nullptr;

	FARPROC WINAPI game_get_proc_address(HMODULE module, LPCSTR name)
	{
		const auto result = real_get_proc_address(module, name);
		if (result && !IS_INTRESOURCE(name) && std::strcmp(name, "DirectInput8Create") == 0)
		{
			real_direct_input8_create = reinterpret_cast<decltype(&DirectInput8Create)>(result);
			return reinterpret_cast<FARPROC>(&game_direct_input8_create);
		}
		return result;
	}

	// An [Online] value by the fix's one rule (ini_rules.hpp): "" when it isn't set.
	std::string online_value(const wchar_t* key)
	{
		return ini::text(L"Online", key).value_or("");
	}

	void install_hud_mouse_buttons(HMODULE game)
	{
		const auto setting = ini::text(L"Display", L"HideHudMouseButtons");
		const auto base = reinterpret_cast<std::uintptr_t>(game);
		if (setting == "1" && base != hud_mouse_buttons::retail_base)
		{
			logger::write("HUD mouse buttons: skipped (unsupported image base)");
			return;
		}

		using hud_mouse_buttons::status;
		const auto patch = hud_mouse_buttons::apply(static_cast<patch_transaction::address>(base), setting);
		if (patch.state == status::installed)
			logger::write("HUD mouse buttons: installed (both draws and both mouse targets hidden)");
		else if (patch.state == status::unsafe)
		{
			logger::write("HUD mouse buttons: %s; refusing startup", patch.reason.c_str());
			TerminateProcess(GetCurrentProcess(), 1);
		}
		else if (patch.state != status::disabled)
			logger::write("HUD mouse buttons: skipped (%s)", patch.reason.c_str());
	}

	void install()
	{
		logger::write("XML2 Fix " FIX_RELEASE_VERSION);
		iat_hook::configure(ini::flag(L"Debug", L"HookSingleThunkImports", true),
			[](HMODULE module, iat_hook::table_form form, bool enabled)
			{
				wchar_t path[MAX_PATH]{};
				const auto length = GetModuleFileNameW(module, path, MAX_PATH);
				const wchar_t* file = L"<mapped image>";
				if (length && length < MAX_PATH)
				{
					const auto* slash = std::wcsrchr(path, L'\\');
					file = slash ? slash + 1 : path;
				}
				const char* single = enabled ? "single-thunk, matched by address" : "single-thunk, address matching disabled";
				logger::write_once("import-form:" + std::to_string(reinterpret_cast<std::uintptr_t>(module)),
				                   "imports: %ls: %s%s", file,
				                   form == iat_hook::table_form::name_table ? "name table" : single,
				                   form == iat_hook::table_form::mixed ? " (also name table)" : "");
			});
		gamepad_fix::use_profile(pad_profile::logitech_dual_action);
		// A valid value reads the same with either fallback; an absent, empty or invalid one does not.
		const bool scan_value = ini::flag(L"Input", L"CacheDeviceScan", true);
		const bool scan_set = scan_value == ini::flag(L"Input", L"CacheDeviceScan", false);
		const char* const wine = gamepad_fix::wine_version();
		const bool cache_device_scan =
			gamepad_fix::cache_device_scan_choice(scan_set ? std::optional<bool>(scan_value) : std::nullopt, wine != nullptr);
		if (wine && scan_set)
			logger::write("input: running under Wine %s - [Input] CacheDeviceScan=%d is set in xml2-fix.ini, so it is used", wine, cache_device_scan ? 1 : 0);
		else if (wine)
			logger::write("input: running under Wine %s - [Input] CacheDeviceScan is not set, so it defaults to 0 here (background controller scans off; CacheDeviceScan=1 turns them on)", wine);
		gamepad_fix::cache_device_scan(cache_device_scan);
		// [Test] VirtualPads: pads with nothing plugged in, in both DirectInput paths below - read before either exists.
		virtual_pad::install();
		xml2_pad_bindings::install();

		e4_core::configure();
		e4_observe::configure();
		const HMODULE game = GetModuleHandleW(nullptr);
		// E12: XMen2.exe's address space - the 2 GB guard when the build's exe is large-address-aware, and the crash
		// line in this log. First, before anything here allocates: refuses nothing, changes no game behaviour.
		address_space::install(game);
		no_activate::install(game); // also protects startup notices; before display/title save their imports
		input_worker::install(game);
		pad_hotplug::install(game);
		// The button prompts: the pad's names for a player on a pad, the power wheel's buttons of play. Code and
		// data the game runs from its first menu on; none of the sites is another module's.
		// On the co-op screens a pad's X and Y are the screens' own buttons (online_menus_rules.hpp): the prompts name them
		// and the screens read them, both from the same device tracker.
		pad_prompts::set_menu_scope(&online_menus::pad_prompt_scope);
		online_menus::set_pad_probe(&pad_prompts::pad_shown);
		online_menus::set_pointer_probe(&display::pointer_pixel);
		online_menus::set_keyboard_note(&pad_prompts::note_keyboard);
		pad_prompts::install(game);
		lc_fonts::install(game);
		real_get_proc_address = reinterpret_cast<get_proc_address_t>(
			iat_hook::hook(game, "KERNEL32.dll", "GetProcAddress", 0, reinterpret_cast<void*>(&game_get_proc_address)));
		if (!real_get_proc_address)
		{
			logger::write("GetProcAddress hook unavailable - the game's own DirectInput 8 stays unfixed");
		}
		else logger::write("GetProcAddress hooked - the game's own DirectInput 8 can use the pad fix");

		// [Online] LocalIP: which of this PC's addresses the game takes for its own (its LocalIP, its game
		// socket's and its heartbeats' first address) - it resolves its own host name, from the Play Online
		// screen on, so the same gethostbyname hook arranges that answer.
		openspy_redirect::install(game, online_rules::choose(online_value(L"Domain"), online_value(L"Server")),
		                          local_ip_rules::choose(online_value(L"LocalIP")));

		if (ini::flag(L"Debug", L"LogNetwork", false))
		{
			net_trace::install(game);
		}
		// [Dev] NetFakeLoss/NetFakeLag/NetFakeJitter: test-only impairment of the game's UDP sends (and GNS's, same values).
		net_impair::install(game);
		// [Online] GameVersion: the string the game copies into its network code at start-up and when online
		// opens - here, before any of its code runs.
		game_version::install(game);
		script_pools::require_agreement(game); // a ScriptPools-only opt-in must join the shared startup transaction
		if (!game_version::startup_allowed()) return;
		// Economy owns the roller loop. Install X1Leader's pain/classification
		// bridges while their full retail guards still precede the union writes.
		if (ini::flag(L"Game",L"Xml1Economy",false)) x1_leader::install(game);

		// The one startup transaction (docs/entity-capacity-phase-a-plan.md section 7): the shared gameplay
		// agreement's refusal and transport sites, the LC save seam, [Limits] MoveTriggers and the entity-capacity
		// install contribute their guards and writes; every expectation is unioned and checked once, every touched
		// page acquired once, and nothing is published unless the whole set verified. A refusal leaves stock bytes.
		patch_transaction::transaction startup;
		e4_core::require_agreement(game);
		if(e4_core_state::eligible){npc_power::register_ai_layout();npc_semi_auto::register_ai_layout();mold_controller::register_ai_layout();xml1_turrets::register_ai_layout();}
		e4_core::prepare(game);
		resident_stats::require_agreement(game);
		motion_pool::require_agreement(game);
		char_sounds::require_agreement(game);
		anim_enums::contribute(startup, game);
		particle_scratch::require_agreement(game);
		effect_pools::require_agreement(game);
		if (game_version::needs_gameplay_agreement()) gameplay_agreement::contribute(startup, game);

		new_game::install(game);
		// [Save] Format=lc: the LC save format's disk seam (the card's nine file methods, the stream helpers'
		// skip branches, the zone placement file's bytes), used from the first save menu on. After new_game, whose
		// [Game] SaveFolder re-points the folder the card builds at start-up and this reads at its first file
		// operation. The entity-capacity install chooses the native save layout before the seam is contributed.
		native_save_layout::prepare(startup, game);
		save_format::contribute(startup, game);
		limits::contribute(startup, game, entity_capacity::owns_arena_teardown());
		xml1_economy::prepare(startup, game);
		entity_capacity::contribute(startup, game);
		// [Online] ReceiveValidation: the stock dispatch guard. Optional and independent: a guard mismatch skips it
		// (one log line), it shares no bytes with any other contribution, and OFF contributes nothing.
		receive_validation::contribute(startup, game);
        discord_presence::register_stats_layout(); forced_teams::register_stats_layout();
        revival_cost::register_stats_layout(); xp_curve::register_stats_layout();
        resident_stats::contribute(startup,game);
		if(e4_core_state::prepared){
			actor_pools::contribute(startup,game);
			char_sounds::contribute(startup,game);
			motion_pool::contribute(startup,game);
			e4_core::contribute(startup,game);
		}
		const auto committed = startup.commit();
		e4_core::after_commit(committed==patch_transaction::outcome::committed);
		logger::write("startup transaction: %s (%s)", patch_transaction::name(committed), startup.report().c_str());
		entity_capacity::after_commit(committed == patch_transaction::outcome::committed, committed == patch_transaction::outcome::rollback_failed);
		native_save_layout::after_commit(committed);
		xml1_economy::after_commit(committed);
		if (!native_save_layout::startup_allowed() || !save_format::startup_allowed() || !entity_capacity::startup_allowed()) return;
		// R1 uses the published entity layout for its strict actor-capacity check.
		patch_transaction::transaction sounds;
		if(!e4_core::installed())char_sounds::contribute(sounds, game);
		const auto sound_result = sounds.commit();
		if (sounds.contributions()) logger::write("CharSounds transaction: %s (%s)", patch_transaction::name(sound_result), sounds.report().c_str());
		if (!game_version::startup_allowed()) return;
		actor_pools::install(game); // publishes CAI descriptor before every A12/A13 consumer
		if (!game_version::startup_allowed()) return;
		// Start background work only after required startup hooks have verified.
		// XInput's first call can take seconds (xinput_pad.hpp): made on a thread of its own, which runs once
		// the loader is done, so the game's thread never waits for it; pads read as idle until then.
		xinput_pad::start(cache_device_scan);
		save_content_guards::install(game);
		save_trace::install(game);
		// What the end credits run: one push operand in CREDITS_MENU, used only when a campaign ends.
		postgame::install(game);
		// The main menu's item names: the push operands of MAIN_MENU's own code (mouse, Quit), used from the
		// first main menu on.
		main_menu::install(game);
		classic_main_backdrop::install(game);
		classic_main_panels::install(game);
		// The first game's main-menu Danger Room gate ([Game] DangerRoomGate): MAIN_MENU vt+0x10.
		danger_room_gate::install(game);
		// The Review menu's tabs: five imm8s in REVIEW_PATHS_MENU's own code, used from the first Review on.
		review_menu::install(game);
		// [Input] CutsceneMouse: the mouse handler's lock test (0x5fa2d4) also stops the mouse in a cinematic, as
		// the keys and pads are; used from the first zone on.
		cutscene_mouse::install(game);
		personal_item_text::install(game);
		// An Xtraction Point's Xtract choice ([Game] Xtract=0): two bytes in extractionPoint's own
		// code, used from the first Xtraction Point on.
		xtract::install(game);
		// The first game's revival price ([Game] RevivalCost=xml1): a jump over 0x4b8830's first instruction.
		revival_cost::install(game);
		// X-Men Legends 1's level table, cap and kill XP. Here, in DllMain, before the exe's entry point: the game
		// first asks for a level's XP (0x448a90, which builds XML2's table on that call) when it loads the herostat at
		// start-up (0x4ba1d9, every hero's starting level), and its first kill, level check or XP bar come later still,
		// so every read of the table and the cap is the patched one. None of its sites is anyone else's; its level
		// recompute guard spans profile progress's notification (0x4b7e17, written earlier by save_format), which it
		// accepts in exactly that module's bytes (xp_curve_rules.hpp, resident writes).
		xp_curve::install(game);
		// [Balance]: X-Men Legends 1's combat numbers. Calls and one jump in the health, damage and roll functions and the
		// style reader, first run when a character or a style loads; none of its sites or guards is anyone else's.
		balance::install(game);
		// [Balance] ReceiveRounding / DamageCap (rule 41, requested only): XML1's integer receive stages (0x437a54,
		// 0x437a75) and its 32000 cap (0x453bfd, 0x453c0c); none of these bytes is another module's.
		balance_parity::install(game);
		if (balance_parity::requested())
			gameplay_agreement::register_rule(gameplay_capabilities::balance_parity_id, balance_parity_rules::agreement_revision,
				balance_parity::values(), balance_parity::verified());
		// The stats screen's help text: the two literals that name [Balance] numbers (health per body, the
		// strike bonus) follow the same applied values, through the string manager's vt+8; every other
		// string passes to the game's getter. After balance: it reads what balance applied.
		// [Game] DoubleHeal=0 before the help texts: stat_help drops the double-heal lines only once it is in.
		double_heal::install(game);
		stat_help::install(game);
		// The forced parties' script functions (seatParty and the rest). The game registers its script
		// functions exactly once, from its own init: 0x40197b -> game vt+0x13c (0x46b750) -> the
		// script interface's vt+0 (0x49fe30), which pushes its table and count and calls 0x4d75a0. That
		// runs long after this DllMain (below: before the exe's entry point), so the two push operands
		// are re-pointed at the DLL's longer table here, and every script - they compile from the first
		// menu on, which is when names are looked up - sees the new functions. After new_game: both
		// patch push operands of script-facing code; nothing here depends on limits or test_input (the
		// pipe's "script" command compiles its statement when it runs, with the functions in place).
		// [Limits] ScriptFunctions: the game's 320 script function names raised (the fix's own already fill
		// them). Two code sites of the registration and the compile-time lookup, both first run by the same
		// registration; before forced_teams, whose table carries any [Test] probes.
		script_functions::install(game);
		script_pools::install(game);
		forced_teams::install(game);
		// seatParty revives a fallen seated hero (the first game's mission start resets every hero's vitals): what spawns
		// at the next zone load, so every peer must seat alike (rule 63). Requested = [Game] ForcedTeams present.
		if (forced_teams::requested())
			gameplay_agreement::register_rule(gameplay_capabilities::forced_party_revival_id, 1, gameplay_capabilities::forced_revival_values(forced_teams::revives()),
			                                  forced_teams::revives());
		online_menus::install(game);
		// The shared XML1 boss dispatcher installs Master Mold ([Game] Xml1MasterMold) and the bosses [Game] Xml1Bosses
		// lists in one transaction (one brain-dispatch detour); nothing requested writes nothing.
		xml1_bosses::install(game);
		lockon_effects::install(game);
		if (lockon_effects::requested())
			gameplay_agreement::register_rule(gameplay_capabilities::lockon_aim_id, 1,
				{lockon_effects::installed() ? 1u : 0u,0,0,0}, lockon_effects::verified());
		// XML1 scan turrets ([Game] Xml1Turrets, builder [Xml1Turrets]): one pointer of the native event
		// scheduler's vtable (its per-frame dispatch); after mold_controller, whose query guards it shares.
		xml1_turrets::install(game);
		// X-Men Legends 1's solo mode ([Game] SoloMode): six AI sites, one transaction; its script function is the
		// forced parties' setSoloMode (above), which does nothing unless these sites installed.
		solo_mode::install(game);
		if (!game_version::startup_allowed()) return;
		// XML1 controllers in the shared gameplay record (docs/gameplay-agreement.md): online play is lockstep, so
		// every peer runs Master Mold's native AI update and must have the same effective controller (rule 3).
		// The scan turrets run from the same lockstep update on every peer (rule 4): a process that does not request
		// them advertises revision 1 verified off, as 1.4.0 did.
		// Registering a requested controller enlists the agreement even in a non-LC installation.
		// The script function limit (rule 14): a peer whose raise was refused drops every statement calling a function
		// past 320 while the other runs it, so peers agree on the installed capacity; a requested raise that didn't
		// install is unverified and closes host/join. Plain XML2 (no key, no ForcedTeams) advertises {0,0,0,0}. Only an
		// explicit [Limits] ScriptFunctions enlists the agreement by itself (script_functions.hpp).
		if (game_version::needs_gameplay_agreement() || mold_controller::requested() || xml1_turrets::requested() ||
		    script_functions::requested_by_key() || online_menus::requested())
		{
			const auto mold = mold_controller::capability();
			gameplay_agreement::register_rule(gameplay_capabilities::master_mold_id, xml1_capability_rules::master_mold_revision_for(mold_controller::requested()), mold.values, mold.verified);
			const auto turrets = xml1_turrets::capability();
			gameplay_agreement::register_rule(gameplay_capabilities::turret_controller_id, xml1_capability_rules::turret_revision_for(xml1_turrets::requested()), turrets.values, turrets.verified);
			const auto functions = script_functions::capability();
			gameplay_agreement::register_rule(gameplay_capabilities::script_functions_id, script_functions_rules::agreement_revision, functions.values, functions.verified);
		}
		// XML1 boss brains (rule 40, requested only): every peer runs the same overlay from the lockstep AI update.
		if (xml1_bosses::requested())
		{
			const auto bosses = xml1_bosses::capability();
			gameplay_agreement::register_rule(gameplay_capabilities::xml1_bosses_id, xml1_capability_rules::bosses_revision, bosses.values, bosses.verified);
		}
		// Solo mode changes what every peer's AI heroes do (rule 8): peers must agree on it like the controllers.
		if (game_version::needs_gameplay_agreement() || solo_mode::requested())
		{
			const auto solo = solo_mode::capability();
			gameplay_agreement::register_rule(gameplay_capabilities::solo_mode_id, 1, solo.values, solo.verified);
		}
		// XML1 breakable parts ([Game] Xml1Multipart): part health, break roll, effects and disabled attacks change
		// the lockstep simulation, so peers must agree (rule 6, revision 1, {installed, part-logic revision, 0, 0}).
		multipart::install(game);
		if (game_version::needs_gameplay_agreement() || multipart::requested())
		{
			const auto parts = multipart::capability();
			gameplay_agreement::register_rule(gameplay_capabilities::multipart_id, 1, parts.values, parts.verified);
		}
		// The Xtraction menus are built by every peer from its own script run and driven by the activator's input, and
		// the revival price is debited by every peer: the option lists and the price must be the same everywhere (rule 10;
		// revision 3 with RevivalCost requested: the first game's group price, refused by the 200 * level^2 revision 2).
		if (game_version::needs_gameplay_agreement() || xtract::requested() || revival_cost::requested())
			gameplay_agreement::register_rule(gameplay_capabilities::xtraction_services_id,
			                                  gameplay_capabilities::xtraction_revision(xtract::requested(), revival_cost::requested()),
			                                  xtract::capability(revival_cost::installed()), xtract::verified() && revival_cost::verified());
		// Conversations written for XML1's engine ([Game] AutoAdvance, ReplyVoices, ReplyCursor; on by default):
		// three code sites of the conversation system, used from the first conversation on; independent of the
		// patches above (none of its sites or guards is anyone else's).
		conversations::install(game);
		// Online conversations decided from lockstep state only ([Game] OnlineConversations=lockstep): which frame a line changes
		// on draws from the shared random generator, so every peer must run the same decision (rule 27, requested only).
		if (conversations::online_requested())
			gameplay_agreement::register_rule(gameplay_capabilities::online_conversations_id, 1, conversations::online_values(), conversations::online_verified());
		confirmation_release::install(game);
		explosive_first_hit::install(game);
		if (game_version::needs_gameplay_agreement())
			gameplay_agreement::register_rule(gameplay_capabilities::explosive_first_hit_id,1,{explosive_first_hit::installed() ? 1u : 0u,0,0,0},explosive_first_hit::verified());
		// X-Men Legends 1's skill and stat point rules ([Game] RankCosts, LevelSkillPoints, LevelStatPoints): the rank
		// costs (the skills screen, its buyable test, the automatic spending, the respec, losing levels) and the points per
		// level (the level processing's grant and take-back). ORDER: after forced_teams::install - forced_teams guards the
		// level processing's grant (0x4bbb54..0x4bbb75, the addSkillPoints evidence) as retail at its own install, and
		// LevelSkillPoints / LevelStatPoints patch 0x4bbb56 and 0x4bbb68 inside it; installed first, ForcedTeams would
		// refuse. No other installer writes or guards these sites. Every peer charges and grants alike (rule 5), or their
		// heroes' points drift apart.
		rank_costs::install(game);
		if (game_version::needs_gameplay_agreement())
		{
			const auto costs = rank_costs::capability();
			gameplay_agreement::register_rule(gameplay_capabilities::rank_costs_id, xml1_capability_rules::rank_costs_revision, costs.values, costs.verified);
		}
		// X-Men Legends 1's stats `leader` bit (issue #15): two tests of actor+0x3db bit 3 - the pain
		// gate (0x43597b, no hero flinch vs a leader-owned projectile) and the death-drop roller
		// (0x46e4ed + count 0x46e735 + forced pick 0x46e774: X-Men Legends 1's leader drop rule) - for the actors
		// the build's Data\x1leader.txt names; XML2's own x3-variant actors keep the native path.
		x1_leader::install(game);
		if (game_version::needs_gameplay_agreement())
			gameplay_agreement::register_rule(gameplay_capabilities::x1_leader_id,2,{x1_leader::installed() ? 1u : 0u,x1_leader::installed() ? 1u : 0u,0,0},x1_leader::verified()); // revision 2: the second value 1 = the first game's drop rule (XBE roller) for listed actors
		// X-Men Legends 1's death threshold ([Game] DeathRule=xml1, docs/death-threshold.md): eight comparisons of the
		// damage functions and a jump at the death branch's entry, used from the first hit on. Online play is lockstep,
		// so when an entity dies is part of the shared gameplay record (rule 9); a requested rule enlists the agreement
		// even in a non-LC installation.
		death_threshold::install(game);
		if (game_version::needs_gameplay_agreement() || death_threshold::requested())
			gameplay_agreement::register_rule(gameplay_capabilities::death_threshold_id,1,death_threshold::values(),death_threshold::verified());
		// X-Men Legends 1's pack amount ([Game] PackAmount=xml1): the two single-amount fractions in restoreHealth /
		// restoreEnergy, used from the first pack on; none of its sites or guards is anyone else's. Every peer computes
		// its own heals, so the effective value is a gameplay rule (13); asking for it enlists the agreement.
		pack_amount::install(game);
		if (game_version::needs_gameplay_agreement() || pack_amount::requested())
		{
			const auto packs = xml1_capability_rules::pack_amount(pack_amount::requested(), pack_amount::installed());
			gameplay_agreement::register_rule(gameplay_capabilities::pack_amount_id, xml1_capability_rules::pack_amount_revision, packs.values, packs.verified);
		}
		// X-Men Legends 1's power use for computer-controlled characters ([Game] NpcPowerRule=xml1,
		// docs/npc-power-rule.md): enemies pay for powers, the melee-range power decision every 2.0 s with half of the
		// energy. Online play is lockstep, so AI decisions and enemy energy are part of the shared gameplay record (rule
		// 16); a requested rule enlists the agreement even in a non-LC installation.
		npc_power::install(game);
		npc_semi_auto::install(game);
		if (game_version::needs_gameplay_agreement() || npc_power::requested() || npc_semi_auto::requested())
			gameplay_agreement::register_rule(gameplay_capabilities::npc_power_rule_id,
				npc_power::revision_for(npc_power::requested() || npc_semi_auto::requested()),
				npc_semi_auto::values(npc_power::values()), npc_power::verified() && npc_semi_auto::verified(),
				npc_semi_auto::detail());
		stun_rule::install(game);
		control_life::install(game);
		shared_handlers::install(game);
		if (shared_handlers::requested())
			gameplay_agreement::register_rule(gameplay_capabilities::shared_handlers_id, shared_handlers::revision(),
				shared_handlers::values(), shared_handlers::verified());
		// New opt-in rule: absence preserves the released LC OFF digest.
		if (stun_rule::requested())
			gameplay_agreement::register_rule(gameplay_capabilities::stun_rule_id, stun_rule::revision, stun_rule::values(), stun_rule::verified());
		// [Game] DeathSwitchClear: the hero handed a dead hero's controller stops its AI walk (docs/death-switch.md). One
		// call in onDeath's own code, used from the first death on. Online play is lockstep, so every peer must hand
		// over the same way (rule 15); a requested switch enlists the agreement even in a non-LC installation.
		death_switch::install(game);
		if (game_version::needs_gameplay_agreement() || death_switch::requested())
		{
			const auto handover = death_switch::capability();
			gameplay_agreement::register_rule(gameplay_capabilities::death_switch_clear_id, death_switch_rules::revision, handover.values, handover.verified);
		}
		if (!save_limits::installed()) objective_text::install(game);
		// Before any of XMen2.exe's own code runs, as the engine limit adjuster must be: this DLL is a
		// static import of libIGDisplay.dll, which XMen2.exe imports statically, so Windows runs this
		// DllMain while it loads the process - before the exe's entry point (0x6725f4, the CRT start-up
		// that runs its static initialisers and then WinMain; the exe has no TLS callbacks). The game
		// first asks for the actor table (getter 0x56b8e0) and the resource name table (0x55af80) from
		// the CPrecacheMgr constructor, during its start-up.
		limits::install(game);
		limits::register_resource_agreement();
		// R3 uses the published ActorSlots bound before the lazy motion pool exists.
		patch_transaction::transaction motions;
		if(!e4_core::installed())motion_pool::contribute(motions, game);
		const auto motion_result = motions.commit();
		if (motions.contributions()) logger::write("MotionPool transaction: %s (%s)", patch_transaction::name(motion_result), motions.report().c_str());
		if (!game_version::startup_allowed()) return;
		// [Limits] IGBCache is rule 31 (IGBCache): a full cache refuses a zone's map IGB (the game reloads the previous
		// zone) and every model past it, so co-op peers must share the capacity. Requested only: absent or stock adds no
		// entry (the released record); a requested raise that did not install is unverified (host/join closed).
		if (limits::igb_cache_requested())
			gameplay_agreement::register_rule(gameplay_capabilities::igb_cache_id, 1, limits::igb_cache_values(), limits::igb_cache_installed());
		// [Engine] ModelPools: the model aggregate (0x7bf6d0) is built at the first getter call, after this.
		// ModelPools, W3-9, W3-4, W3-7, W3-5, W3-6: installed inside limits::install (limits::install_effect_rows),
		// after ActorSlots and before the style manager (DESIGN revision 2 section 7).
		// A raise is rule 28 (ModelPools): a full pool refuses spawns, so co-op peers must share the capacities.
		// Requested only: absent/off adds no entry (the released record); a requested raise that failed is unverified.
		if (model_pools::requested())
			gameplay_agreement::register_rule(gameplay_capabilities::model_pools_id, model_pools_rules::agreement_revision,
				model_pools::agreement_values(), model_pools::verified());
		// [Online] TickRate: the online frame's 1/30 s as 1/60 s (docs/online-tick-rate.md). Before the exe's code runs.
		// Rule 29 revision 2 agrees on host-owned session pacing support, not a guest's
        // local rate. Numeric settings arrive before admission in the roster/native
        // handshake. A refused timer patch closes admission instead of mixing rates.
		online_tick::install(game);
		if (online_tick::requested())
			gameplay_agreement::register_rule(gameplay_capabilities::tick_rate_id, online_tick::revision(),
				online_tick::agreement_values(), online_tick::verified());
		geometry_sharing::install(game);
		ladder_paths::install(game);
		// X-Men Legends 1's rule for breaking objects ([Game] BreakRule=xml1): one vtable slot of the combat object and
		// two code sites of the objects' own (their structure read and their damage gate), used from the first zone on;
		// none of its sites or guards is anyone else's.
		break_rule::install(game);
		// X-Men Legends 1's zone placement without crushes ([Game] PlacementCrush=xml1): the objects' touch slot (0x498ef0),
		// refused while an object is settled on the floor (each object at a zone's load and 0.5 s after any spawn in play:
		// death drops, script-spawned props, debris - the first game has no settle at all); no other module hooks it.
		placement_crush::install(game);
		world_impact::install(game);
		box_harm::install(game);
		harm_loop_startup::install(game);
		harm_single_chain::install(game);
		if (box_harm::requested())
			gameplay_agreement::register_rule(gameplay_capabilities::box_harm_origin_id, 1,
				{box_harm::installed() ? 1u : 0u,0,0,0}, box_harm::verified());
		danger_room_party::install(game);
		if (harm_single_chain::requested())
			gameplay_agreement::register_rule(gameplay_capabilities::harm_single_chain_id, 1,
				{harm_single_chain::installed() ? 1u : 0u,0,0,0}, harm_single_chain::verified());
		danger_room_healthbars::install(game);
		// Results text only; reward grants, eligibility and earned bits remain native.
		danger_room_prizes::install(game);
		// Target subtitle only: reads current affecters without changing combat
		// state or consuming RNG. It needs no gameplay-agreement record.
		resistance_display::install(game);
		classic_hud::install(game);
		codex_menu::install(game);
		// [Game] ClassicObjectives=1: the PDA objective page lists visible objectives only and opens on the current one
		// (docs/classic-objectives.md). Local menu presentation: no gameplay-agreement record.
		classic_objectives::install(game);
		// XML1's speaker labels ([Game] ClassicSpeakers=1): the line parser's two calls of its common part; display only,
		// no agreement record (the label is drawn text; the speaker key, portrait and talk animation are the game's own).
		speaker_label::install(game);
		// The team-combo popup never draws without both heads (owner crash 2026-10-23: a null head at 0x5a6845 when a
		// model pool was full): one HUD vtable slot (0x69dd58) no other module touches; display only, no agreement record.
		combo_heads::install(game);
		if (danger_room_healthbars::requested())
			gameplay_agreement::register_rule(gameplay_capabilities::danger_room_healthbars_id, 1,
				{danger_room_healthbars::installed() ? 1u : 0u,0,0,0}, danger_room_healthbars::verified());
		if (danger_room_party::requested())
			gameplay_agreement::register_rule(gameplay_capabilities::danger_room_party_id, 1,
				{danger_room_party::installed() ? 1u : 0u,0,0,0}, danger_room_party::verified());
		if (world_impact::requested())
			gameplay_agreement::register_rule(gameplay_capabilities::object_world_impact_id, 1,
				{world_impact::installed() ? 1u : 0u,0,0,0}, world_impact::verified());
		// [Game] WorldBackfaces=xml1 (requested-only, rule 30, docs/world-backfaces.md): one operand of the movement
		// trace helper 0x4a9650 (0x4a96c1), first run by the first movement update; no other module patches it.
		world_backfaces::install(game);
		if (world_backfaces::requested())
			gameplay_agreement::register_rule(gameplay_capabilities::world_backfaces_id, world_backfaces_rules::agreement_revision,
				world_backfaces::values(), world_backfaces::verified(), world_backfaces::detail());
		// [Game] LiftRule=xml1 (requested-only, rule 38, docs/lift-rule.md): the heaviness clamp 0x498991 (after
		// break_rule's 0x498970 bridge, which it does not touch) and the lift test's heaviness compare 0x427fa3.
		lift_rule::install(game);
		if (lift_rule::requested())
			gameplay_agreement::register_rule(gameplay_capabilities::lift_rule_id, lift_rule_rules::agreement_revision,
				{lift_rule::installed() ? 1u : 0u,0,0,0}, lift_rule::verified());
		// [Game] Xml1WallCling=xml1 (requested-only, rule 39, docs/xml1-cling.md): the entry of the FightMove handler
		// lookup 0x4fd860 (npc_semi_auto owns its parser call 0x4f6bf6, whose lookup falls through to this entry).
		// After entity_capacity, whose bridges of the contact accessors it accepts.
		xml1_cling::install(game);
		if (xml1_cling::requested())
			gameplay_agreement::register_rule(gameplay_capabilities::wall_cling_id, xml1_cling_rules::agreement_revision,
				{xml1_cling::installed() ? 1u : 0u,0,0,0}, xml1_cling::verified());
		xml1_grab_carry::install(game);
		if (xml1_grab_carry::requested())
			gameplay_agreement::register_rule(gameplay_capabilities::grab_carry_id, xml1_grab_carry_rules::agreement_revision,
				{xml1_grab_carry::installed() ? 1u : 0u, xml1_grab_carry::feature_mask(),0,0}, xml1_grab_carry::verified());
		shared_handlers_c::install(game);
		if (shared_handlers_c::requested())
			gameplay_agreement::register_rule(gameplay_capabilities::shared_handlers_c_id, shared_handlers_c::revision,
				shared_handlers_c::values(), shared_handlers_c::verified());
		xml1_rogue_decide::install(game);
		if (xml1_rogue_decide::requested())
			gameplay_agreement::register_rule(gameplay_capabilities::rogue_decide_id, xml1_rogue_decide_rules::agreement_revision,
				{xml1_rogue_decide::installed() ? 1u : 0u,0,0,0}, xml1_rogue_decide::verified());
		// X-Men Legends 1's packs ([Game] DoubleHeal=0, installed above, before stat_help): two branches of restoreHealth /
		// restoreEnergy; no other module patches them.
		// Both change what each peer simulates (objects broken while a zone settles; how much a pack heals): rules 11
		// and 12 of the shared gameplay record. A requested change enlists the agreement even without LC, as rule 3.
		if (game_version::needs_gameplay_agreement() || placement_crush::requested())
		{
			const auto crush = xml1_capability_rules::installed_switch(placement_crush::requested(), placement_crush::installed());
			gameplay_agreement::register_rule(gameplay_capabilities::placement_crush_id, xml1_capability_rules::placement_crush_revision, crush.values, crush.verified);
		}
		if (game_version::needs_gameplay_agreement() || double_heal::requested())
		{
			const auto heal = xml1_capability_rules::installed_switch(double_heal::requested(), double_heal::installed());
			gameplay_agreement::register_rule(gameplay_capabilities::double_heal_id, xml1_capability_rules::double_heal_revision, heal.values, heal.verified);
		}

		// [Online] Transport=gns (requested-only, rule 25 GnsTransport, docs/gns-transport.md): the participants' game
		// messages over GameNetworkingSockets. Four guarded sites in one transaction; GNS itself starts on the game's
		// thread at the first receive pump, never here. It registers rule 25 itself when it installed.
		// [Online] Host=broker / JoinCode (docs/online-rooms.md): rooms through the project broker - the game socket's
		// datagrams to room members' virtual addresses through GNS P2P connections. Before the transport, which they imply.
		online_room::install(game);
		gns_transport::install(game);
		// [Online] JoinInProgress=1 (requested-only, rule 26 JoinInProgress, docs/join-in-progress.md): after the
		// transport, which it requires.
		join_in_progress::install(game);

		e4_core::verify_consumers();
		if(!game_version::startup_allowed())return;
		e4_observe::install(game);
		// The timed-event pool ([Limits] TimedEvents; raised with the entity capacity): after xml1_turrets and
		// join_in_progress, which guard the manager's retail bytes and its pump slot at their own install.
		event_pool::install(game);
		// Rule 65 (TimedEvents): which pending events survive a busy fight is lockstep state, so peers must share the
		// installed capacity (a 1125 pool overflows and destroys live events where an 8192 one does not). Requested only:
		// plain XML2 and a pool kept retail on purpose add no entry; a requested raise that did not install is unverified.
		if (const auto timed = event_pool::agreement(); timed.registers)
			gameplay_agreement::register_rule(gameplay_capabilities::timed_events_id, event_pool_rules::agreement_revision, timed.values, timed.verified);
		pool_counters::install(game); // D0 has no image writes; D1 is explicit [Test] only
		test_mode::install(game);
		test_input::install(); // first: its screenshots need the display fix's device hook
		install_hud_mouse_buttons(game);
		options_menu::install_pad_bridge(game);
		display::install(game);
        remastered_ui::install(game);
		// [Game] WindowTitle: after the display fix, whose CreateWindowExA hook (borderless / windowed) it then
		// calls with the new title; either order chains.
		window_title::install();

		// The game and the engine DLLs that read game data.
		mod_loader::install({nullptr, "libIGCore.dll", "libIGGfx.dll", "libIGLua.dll", "libIGOpt.dll", "libCriMovie.dll"},
		                    ini::flag(L"Debug", L"LogFiles", false));
		// Alchemy's plugin helper scans an empty repository location = the drive root and loads every DLL there (the Windows
		// leftovers appverifUI.dll / vfcompat.dll on C:\ raised two "Library ... could not be loaded" dialogs): answered
		// "nothing there". After the mod loader, which hooks the same import and would otherwise bypass this.
		plugin_scan::install();
		// [Debug] LoadLibraryTrace: logs the DLL loads and plugin-directory searches of the game and its engine libraries
		// (last, so it also sees the answer the guard above gives).
		load_trace::install(game);

		// Discord Rich Presence ([Discord], on by default): a thread of its own that reads the game's state and
		// talks to Discord's local pipe; it hooks only ExitProcess (the game's import and msvcr71.dll's), to
		// clear the presence on quitting. Its X-Men Legends I port detection reads mods\load-order.txt as the
		// mod loader above does (mod_order.hpp).
		discord_presence::install(game);

		// Freeze only after every participating gameplay installer has registered its effective values.
		if (game_version::needs_gameplay_agreement())
			game_version::bind_gameplay_agreement(gameplay_agreement::commit_verified());
	}
}

BOOL WINAPI DllMain(HINSTANCE instance, const DWORD reason, LPVOID)
{
	if (reason == DLL_PROCESS_ATTACH)
	{
		DisableThreadLibraryCalls(instance);
		install();
		if (!native_save_layout::startup_allowed() || !game_version::startup_allowed() || !save_format::startup_allowed() || !entity_capacity::startup_allowed())
		{
			const std::string startup_reason = !native_save_layout::startup_allowed() ? "The requested W2 native save layout could not be installed.\n" + native_save_layout::startup_error() : !game_version::startup_allowed()
				? std::string(game_version::startup_error())
				: !save_format::startup_allowed() ? "The required LC save/trivia hooks could not be installed.\n" + save_format::startup_error()
				: "The entity-capacity install could not be certified.\n" + entity_capacity::startup_error();
			logger::write("startup: refused: %s", startup_reason.c_str());
			const auto message = startup_reason + "\n\nThe game was not started. Check xml2-fix.log and use a supported executable.";
			MessageBoxA(nullptr, message.c_str(), "XML2 Fix cannot start", MB_OK | MB_ICONERROR);
			logger::write("startup: refusal notice closed; DLL initialization rejected");
			return FALSE;
		}
		// A capacity-only fallback starts the game (stock capacities, online closed): the player is told once, here.
		if (const auto notice = entity_capacity::fallback_notice(); !notice.empty())
		{
			logger::write("startup: entity capacity notice: requested raise not installed; continuing with stock capacities");
			MessageBoxA(nullptr, notice.c_str(), "XML2 Fix: entity capacity unavailable", MB_OK | MB_ICONWARNING);
			logger::write("startup: entity capacity notice closed");
		}
        pool_counters::start_logging();
	}
	else if (reason == DLL_PROCESS_DETACH)
	{
		// The game is closing: online-status.json says `ended` for the launcher (Win32 file calls only).
		online_room::shutdown();
	}
	return TRUE;
}

extern "C"
{
	HRESULT WINAPI proxy_DirectInputCreateA(HINSTANCE instance, DWORD version, LPVOID* out, LPUNKNOWN outer)
	{
		static const auto target = real<HRESULT(WINAPI*)(HINSTANCE, DWORD, LPVOID*, LPUNKNOWN)>("DirectInputCreateA");
		return target ? hooked(target(instance, version, out, outer), out) : DIERR_GENERIC;
	}

	HRESULT WINAPI proxy_DirectInputCreateW(HINSTANCE instance, DWORD version, LPVOID* out, LPUNKNOWN outer)
	{
		static const auto target = real<HRESULT(WINAPI*)(HINSTANCE, DWORD, LPVOID*, LPUNKNOWN)>("DirectInputCreateW");
		return target ? hooked(target(instance, version, out, outer), out) : DIERR_GENERIC;
	}

	HRESULT WINAPI proxy_DirectInputCreateEx(HINSTANCE instance, DWORD version, REFIID riid, LPVOID* out, LPUNKNOWN outer)
	{
		static const auto target = real<HRESULT(WINAPI*)(HINSTANCE, DWORD, REFIID, LPVOID*, LPUNKNOWN)>("DirectInputCreateEx");
		const HRESULT result = target ? hooked(target(instance, version, riid, out, outer), out) : DIERR_GENERIC;
		if (target)
		{
			log_hid_list();
		}
		return result;
	}

	HRESULT WINAPI proxy_DllCanUnloadNow()
	{
		static const auto target = real<HRESULT(WINAPI*)()>("DllCanUnloadNow");
		return target ? target() : S_FALSE;
	}

	HRESULT WINAPI proxy_DllGetClassObject(REFCLSID clsid, REFIID riid, LPVOID* out)
	{
		static const auto target = real<HRESULT(WINAPI*)(REFCLSID, REFIID, LPVOID*)>("DllGetClassObject");
		return target ? target(clsid, riid, out) : CLASS_E_CLASSNOTAVAILABLE;
	}

	HRESULT WINAPI proxy_DllRegisterServer()
	{
		static const auto target = real<HRESULT(WINAPI*)()>("DllRegisterServer");
		return target ? target() : E_FAIL;
	}

	HRESULT WINAPI proxy_DllUnregisterServer()
	{
		static const auto target = real<HRESULT(WINAPI*)()>("DllUnregisterServer");
		return target ? target() : E_FAIL;
	}
}
