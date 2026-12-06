# XML2 Fix 1.11.0 remaining limits

See [Legends Classic known issues](https://github.com/ChronoRixun/legends-classic/blob/main/docs/KNOWN-ISSUES.md)
for campaign fidelity and gameplay limits. Skating works and its duration follows rank; Dark Avalanche's
slow effect matches the original. Neither is an outstanding stop-after-one-burst bug.

- Internet relay, different home networks, three/four separate PCs and long/slow online sessions need
  wider testing. Same-PC pairing is not Internet certification. Host departure ends the session.
- Button prompts after rebinding or Steam Input may be wrong.
- **Unlimited** frame rate (`[Display] FrameRate=0`) can change motion that the game updates once per frame. A player reported slower flight descent with Phoenix. Selecting 60 in Advanced Options restores the stock cap.
- Guard and the 96-live-actor option remain optional and off by default.
- xemu/XML1-recomp save import remains disabled. Larger-format saves are not backward readable by 1.8.x.
- Xtraction return placement has live regression coverage at Interior Quarters and the sewer Healer
  point. The 66-point census includes three story-locked points where Team Management is unavailable;
  it does not certify every roster, save state or multiplayer return at every point.
