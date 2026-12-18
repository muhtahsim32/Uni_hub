# University Capstone Project (C, Ubuntu Terminal)

Modular terminal application with four pillars. Currently implemented: **Academic, Emergency, and Expert Hub Pillars**. Community remains a placeholder.
Runs on **Ubuntu (gcc)** and **Windows (MinGW-w64 / MSYS2 gcc)** from the terminal. Pure C, no extra libraries.

## Files
| File | Purpose |
|------|---------|
| main.c | Only `main()`. Login, then dashboard, repeated until exit. |
| login.c / login.h | Login screen, 3 demo accounts, hidden password input (Windows and Linux). |
| menu.c / menu.h | Main dashboard and pillar selection. |
| emergency.c / emergency.h | Ambulance request, E-cart request, blood donor search, **Student Project Collaboration** (post, join request, author approves/rejects). |
| academic.c / academic.h | Notes, tutor booking, equipment rental, Q&A, **AI Tutor (Llama via Ollama)** and **Mentor Connect**. |
| expert_hub.c / .h | Expert Hub: faculty directory, office hours, direct message, **Support System** (share skills, search problem, legal expert hub, appointment). |
| community.c / .h | Placeholder (teammate). |

## Build and run (Ubuntu / VS Code Terminal)
```bash
gcc -Wall -Wextra -std=c11 main.c login.c menu.c emergency.c academic.c expert_hub.c community.c -o capstone
./capstone
```

Or build and run in one command:
```bash
gcc -Wall -Wextra -std=c11 main.c login.c menu.c emergency.c academic.c expert_hub.c community.c -o capstone && ./capstone
```

On Windows the output file is `capstone.exe` (run `.\capstone.exe`).

In VS Code, press `Ctrl+Shift+B` to build. The `.vscode/tasks.json` file also provides a **Run Uni-Hub Capstone** task.

## Demo accounts (hardcoded for demonstration purposes only)
| User ID | Password |
|---------|----------|
| 253-35-503 | 503h1 |
| 253-35-082 | 082h1 |
| 253-35-130 | 130h1 |

## AI Tutor setup (Ollama + Llama)
1. Install Ollama and pull a Llama model once: `ollama pull llama3.2`
2. Open Academic Pillar -> **6. AI Tutor**. If your model has another name (`ollama list`), use option 5 to change it, or edit `AI_DEFAULT_MODEL` in `academic.c`.
3. If Ollama is missing the program just shows a message; nothing else breaks.

The question is saved in a temporary file (`unihub_ai_prompt.tmp`) and sent with `ollama run <model> < file`, then the temp files are deleted.

## Mentor Connect demo
Mentors Rafi Ahmed and Nadia Karim are linked to accounts `253-35-082` and `253-35-130`. Log in as `253-35-503`, request mentorship, then log in as `253-35-082` and use **Mentor desk** to accept or decline.

## Project Collaboration demo
Emergency Pillar -> **4**. Account `253-35-503` already has one pending join request to approve.

## Demo notice
Ambulance and E-cart requests are simulated. Nothing is actually dispatched.

## Adding the remaining pillars
Academic, Emergency, and Expert Hub are integrated. Community is currently a placeholder.

When those modules are ready:
1. Replace `community.c` / `community.h` with the teammate's module.
2. Keep the public menu function signatures compatible: `int academic_menu(void);`, `int emergency_menu(void);`, `int expert_hub_menu(const char *logged_in_id);` and `int community_menu(void);`.
3. Do not add another `main()` function to any pillar file.
4. Keep the corresponding `.c` files in the GCC command shown above.

Each pillar menu should return `1` when the user goes back to the dashboard and `0` if input ends.

## Adding blood donors
Add a line to the `donors[]` array in `emergency.c`. Keep the phone number as a string.
# Uni_hub
