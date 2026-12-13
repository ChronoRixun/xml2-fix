
#include <WinSock2.h>

#include "iat_hook.hpp"
#include "log.hpp"
#include "openspy_redirect.hpp"

#include <algorithm>
#include <cstdarg>
#include <cstdio>
#include <string>
#include <vector>

namespace
{
	constexpr WORD gethostbyname_ordinal = 52;
	std::string requested_host;
	std::vector<std::string> log_lines;
	int checks = 0, failures = 0;

	hostent* WSAAPI fixture_resolver(const char* name)
	{
		requested_host = name ? name : "";
		if (requested_host == "missing.fixture.example") return nullptr;

		static char address[]{127, 0, 0, 1};
		static char* addresses[]{address, nullptr};
		static char* aliases[]{nullptr};
		static hostent reply{nullptr, aliases, AF_INET, sizeof(address), addresses};
		reply.h_name = requested_host.data();
		return &reply;
	}

	// Fetch this executable's IAT slot on every call.
	__declspec(noinline) hostent* lookup(const char* host) { return gethostbyname(host); }

	void expect(bool ok, const char* what)
	{
		++checks;
		if (ok) return;
		++failures;
		std::printf("FAIL %s\n", what);
	}
}

namespace logger
{
	void write(const char* fmt, ...)
	{
		char line[512];
		va_list args;
		va_start(args, fmt);
		std::vsnprintf(line, sizeof(line), fmt, args);
		va_end(args);
		log_lines.emplace_back(line);
	}

	void write_once(std::string_view, const char* fmt, ...)
	{
		char line[512];
		va_list args;
		va_start(args, fmt);
		std::vsnprintf(line, sizeof(line), fmt, args);
		va_end(args);
		log_lines.emplace_back(line);
	}
}

int main()
{
	const HMODULE module = GetModuleHandleW(nullptr);
	const auto stub = reinterpret_cast<void*>(&fixture_resolver);
	const auto set_resolver = [=](void* replacement) {
		return iat_hook::hook(module, "WS2_32.dll", "gethostbyname", gethostbyname_ordinal, replacement);
	};
	// The production hook chains to this resolver. No call can reach public DNS.
	if (!set_resolver(stub))
	{
		std::puts("FAIL could not install test resolver");
		return 1;
	}

	const char* game_host = "xmenlegpc.master.gamespy.com";
	openspy_redirect::install(module, online_rules::choose("", ""), local_ip_rules::choose("auto"));
	expect(std::count(log_lines.begin(), log_lines.end(), online_rules::redirect_off_message) == 1,
	       "default startup logs the shutdown message once");
	expect(lookup(game_host) && requested_host == game_host, "default leaves the GameSpy hostname unchanged");
	expect(lookup("localhost") && requested_host == "localhost", "default leaves local lookups unchanged");
	expect(set_resolver(stub) != stub, "default retains the LocalIP hook");

	log_lines.clear();
	openspy_redirect::install(module, online_rules::choose("fixture.example", ""), local_ip_rules::choose("first"));
	expect(std::count(log_lines.begin(), log_lines.end(), "online: GameSpy servers redirected to fixture.example") == 1,
	       "explicit Domain logs the configured redirect once");
	expect(std::count(log_lines.begin(), log_lines.end(), online_rules::redirect_off_message) == 0,
	       "explicit Domain does not log the shutdown message");
	expect(lookup(game_host) && requested_host == "xmenlegpc.master.fixture.example", "Domain rewrites the master lookup");
	expect(lookup("natneg2.gamespy.com") && requested_host == "natneg2.fixture.example", "Domain rewrites NAT negotiation");
	expect(lookup("xmenlegpc.gamespy.com.invalid") && requested_host == "xmenlegpc.gamespy.com.invalid",
	       "a look-alike hostname reaches the resolver unchanged");
	expect(!lookup("missing.gamespy.com") && requested_host == "missing.fixture.example",
	       "a self-hosted lookup can report an unresolved name");
	expect(std::count(log_lines.begin(), log_lines.end(),
	                  "online: xmenlegpc.master.gamespy.com -> xmenlegpc.master.fixture.example (resolved)") == 1,
	       "successful self-hosted lookup logs its destination");
	expect(set_resolver(stub) != stub, "explicit Domain hooked the import");

	openspy_redirect::install(module, online_rules::choose("fixture.example", "127.0.0.1"), local_ip_rules::choose("first"));
	expect(lookup(game_host) && requested_host == "127.0.0.1", "Server wins over Domain");
	expect(lookup("xmenlegpc.gamespy.com.invalid") && requested_host == "xmenlegpc.gamespy.com.invalid",
	       "Server leaves a look-alike hostname unchanged");

	std::printf("OpenSpy redirect: %d checks, %d failures (local resolver)\n", checks, failures);
	return failures ? 1 : 0;
}
