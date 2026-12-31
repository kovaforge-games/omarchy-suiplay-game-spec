// The smallest SDL3 program that follows the display, input and session rules
// of the spec. It shows what the pad sends. Menu opens a pause screen; B there
// goes back, A leaves.
//
//   --seconds N   leave after N seconds and print what was measured
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#define APP_ID "io.github.kovaforge_games.PadCheck"
#define VERSION "0.1.0"

static SDL_Gamepad *pads[8];
static bool paused = false, running = true;

static void add_pad(SDL_JoystickID id) {
  for (int i = 0; i < 8; i++)
    if (!pads[i]) { pads[i] = SDL_OpenGamepad(id); return; }
}

static void remove_pad(SDL_JoystickID id) {
  for (int i = 0; i < 8; i++)
    if (pads[i] && SDL_GetGamepadID(pads[i]) == id) { SDL_CloseGamepad(pads[i]); pads[i] = NULL; }
  paused = true; // C4: the built-in pad can be replaced while the game runs
}

static void on_button(int button) {
  if (button == SDL_GAMEPAD_BUTTON_START) paused = !paused;
  else if (paused && button == SDL_GAMEPAD_BUTTON_EAST) paused = false;
  else if (paused && button == SDL_GAMEPAD_BUTTON_SOUTH) running = false;
}

int main(int argc, char **argv) {
  double limit = 0;
  for (int i = 1; i + 1 < argc; i++)
    if (!SDL_strcmp(argv[i], "--seconds")) limit = SDL_atof(argv[i + 1]);

  // I1: this becomes the Wayland app id, which has to match the .desktop file.
  SDL_SetAppMetadata("Pad Check", VERSION, APP_ID);
  if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMEPAD)) {
    SDL_Log("SDL_Init: %s", SDL_GetError());
    return 1;
  }
  // S1: SDL keeps the screen awake by itself while the video system is on.
  // D1 and D3: full screen, and real pixels instead of a 960x600 picture scaled up.
  SDL_Window *window;
  SDL_Renderer *r;
  if (!SDL_CreateWindowAndRenderer("Pad Check", 960, 600,
        SDL_WINDOW_FULLSCREEN | SDL_WINDOW_HIGH_PIXEL_DENSITY, &window, &r)) {
    SDL_Log("window: %s", SDL_GetError());
    return 1;
  }
  SDL_SetRenderVSync(r, 1);
  SDL_HideCursor();
  // D2: lay out in 960x600 and let SDL fit it to whatever the screen is.
  SDL_SetRenderLogicalPresentation(r, 960, 600, SDL_LOGICAL_PRESENTATION_LETTERBOX);

  Uint64 start = SDL_GetTicksNS(), last = start, worst = 0, frames = 0;
  while (running) {
    for (SDL_Event e; SDL_PollEvent(&e);) switch (e.type) {
      case SDL_EVENT_QUIT: running = false; break;
      case SDL_EVENT_GAMEPAD_ADDED: add_pad(e.gdevice.which); break;
      case SDL_EVENT_GAMEPAD_REMOVED: remove_pad(e.gdevice.which); break;
      case SDL_EVENT_GAMEPAD_BUTTON_DOWN: on_button(e.gbutton.button); break;
      case SDL_EVENT_WINDOW_FOCUS_LOST: paused = true; break; // C7
      }

    // C4: every pad counts as one player.
    bool down[SDL_GAMEPAD_BUTTON_COUNT] = {0};
    float axis[SDL_GAMEPAD_AXIS_COUNT] = {0};
    for (int i = 0; i < 8; i++) {
      if (!pads[i]) continue;
      for (int b = 0; b < SDL_GAMEPAD_BUTTON_COUNT; b++) down[b] |= SDL_GetGamepadButton(pads[i], b);
      for (int a = 0; a < SDL_GAMEPAD_AXIS_COUNT; a++) {
        float v = SDL_GetGamepadAxis(pads[i], a) / 32767.0f;
        if (SDL_fabsf(v) > SDL_fabsf(axis[a])) axis[a] = v;
      }
    }

    SDL_SetRenderDrawColor(r, 18, 20, 38, 255);
    SDL_RenderClear(r);
    SDL_SetRenderDrawColor(r, 255, 255, 255, 255);
    SDL_SetRenderScale(r, 2, 2);
    int y = 20;
    SDL_RenderDebugText(r, 20, y, paused ? "PAUSED   Menu or B: go on   A: leave" : "Press anything   Menu: pause");
    for (int b = 0; b < SDL_GAMEPAD_BUTTON_COUNT; b++)
      if (down[b]) SDL_RenderDebugText(r, 20, y += 14, SDL_GetGamepadStringForButton(b));
    for (int a = 0; a < SDL_GAMEPAD_AXIS_COUNT; a++)
      SDL_RenderDebugTextFormat(r, 280, 34 + a * 14, "%-13s %+.2f", SDL_GetGamepadStringForAxis(a), axis[a]);
    SDL_RenderDebugText(r, 20, 280, "Pad Check " VERSION); // I5
    SDL_SetRenderScale(r, 1, 1);
    SDL_RenderPresent(r);

    Uint64 now = SDL_GetTicksNS();
    if (++frames > 30 && now - last > worst) worst = now - last; // skip the start
    last = now;
    if (limit > 0 && now - start > limit * 1e9) running = false;
  }

  int w, h, pw, ph;
  SDL_GetWindowSize(window, &w, &h);
  SDL_GetWindowSizeInPixels(window, &pw, &ph);
  SDL_Log("driver %s, window %dx%d, pixels %dx%d, %.1f fps, slowest frame %.1f ms",
          SDL_GetCurrentVideoDriver(), w, h, pw, ph, frames / ((last - start) / 1e9), worst / 1e6);
  SDL_Quit();
  return 0;
}
