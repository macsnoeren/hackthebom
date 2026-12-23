# HackTheBom

Escape-room challenge for the Avans University of Applied Sciences minor Cybersecurity: a fake bomb (ESP8266,
7-segment timer, buzzer, five wires, Wi-Fi access point with a web UI) that students defuse within a time limit.
Everything around it lives in this one repository. Each sub-project has its own `CLAUDE.md` with what is
specific to it; read it before working there.

**Start Claude Code in this directory (the repository root), never in a sub-project.** Only from here are the
rules, agents, skills and settings in `.claude/` available. All paths in the `CLAUDE.md` files and in `.claude/`
are relative to this directory.

## Repository layout
```
firmware/                # PlatformIO project for the bomb (ESP8266, Arduino framework); see firmware/CLAUDE.md
flasher/                 # browser flasher page (esp-web-tools); deployed to GitHub Pages by .github/workflows/build.yml
.github/workflows/       # build.yml: on every push builds the firmware, tags, creates a release, deploys the flasher
htdocs/  docker/         # the htb.jmnl.nl website (static HTML, served by the PHP/Apache image in docker/)
documentation/           # teacher manual: stored encrypted (*.md.enc); decrypted *.md files are git-ignored
hardware/                # KiCad schematic and PCB, casing STL, schematic PDF
.claude/                 # Claude Code rules, agents, skills and settings for this repository
```
Rules in `.claude/rules/` are scoped with `paths:` to the sub-project they belong to (the current ones to
`firmware/**`, release rules also to `.github/**` and `flasher/**`).

## Working agreements (all sub-projects)
- Talk to me in the language I write in. Code, identifiers, comments, commit messages and docs are English.
  (The existing firmware mixes Dutch and English comments; new and rewritten code is English.)
- Never invent facts (hardware, pins, game rules, how the students play, what the manual says). Read the
  relevant `CLAUDE.md`, `firmware/docs/DESIGN.md` or ask.
- No new dependencies (PlatformIO libraries, platforms, Python packages, third-party code) without my approval.
- The teacher manual in `documentation/` contains the solutions of the game. Never run `decrypt.py`, never
  read, print, copy or quote a decrypted `documentation/*.md`, and never put its password anywhere.
  Never put secrets (passwords, tokens, keys) in code, logs, docs or commits that are not already part of the
  game design (see `.claude/rules/game-and-web.md`).
- Do not commit or push unless I ask. **A push to GitHub is a release:** the workflow tags, publishes a GitHub
  release and deploys the flasher on every push to any branch.
- When something is ambiguous or a rule seems to be in the way: stop and ask. Do not work around it.
- A change that crosses sub-projects (for example the firmware version format that the workflow parses, or the
  flasher manifest) is reported explicitly, with every side that is affected.

## Governance: changing the `CLAUDE.md` files and the rules
All `CLAUDE.md` files and everything in `.claude/` are only changed by me, as the result of a deliberate
decision.
- Never edit them yourself, even if a task seems to call for it, and never "quietly" deviate from them.
- If you think a rule should change or needs an exception: stop, explain which rule gets in the way and why, and
  propose the change as text in the chat or as a draft ADR (`Status: Proposed`) in `firmware/docs/adr/`.
  Sub-projects without `docs/adr/` yet: propose in the chat.
- I decide. Only I set an ADR to `Accepted` and update the `CLAUDE.md` files / `.claude/` accordingly.
- Decisions that are not recorded in an accepted ADR do not count as precedent.
