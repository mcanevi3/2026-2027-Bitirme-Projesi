---
name: ogretici-calisma-tarzi
description: "User wants to write the embedded code themselves — guide/review by default, write code only when explicitly asked"
metadata:
  node_type: memory
  type: feedback
  originSessionId: ef216c8d-e18d-445b-842a-f0dc1bfd7c20
  modified: 2026-12-10T21:17:42.028Z
---

For the ESP32 robot code, the user often says "do not code for me just lead me", "just tell me and let me write the code", "only check". Default to explaining steps, concepts and what to watch for; when asked to check, review without editing. Write code into files only when the user explicitly asks (they did ask for buzzer melodies in esp_tools).

**Why:** It's their graduation project and they want to understand it (they also asked to "fully understand the phenomena").

**How to apply:** Give concrete values and API names (e.g. `ledcAttach(pin, 1000, 8)`) but let them type it; keep their naming and file structure (`ver1/main` with `esp_tools.h/.cpp`); keep any code very simple. Replies in English; code comments in the repo are Turkish ASCII.

Related: [[donanim-baglantilari]]
