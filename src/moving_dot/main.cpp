#include <app.hpp>
#include <color.hpp>

#include <algorithm>
#include <cmath>
#include <limits>
#include <optional>

class ThisApp : public DumbApp {
public:
    ThisApp();

    SDL_AppResult init(int, char**) override;
    SDL_AppResult iterate(float) override;

private:
    void update(float);
    SDL_AppResult render();

    float fps = 60.;

    float point_size = 20.;
    float point_speed = 200.;

    float point_x;
    float point_y;
};

ThisApp::ThisApp() {
    cmd_parser.add_option("-f,--fps", fps, "Set target FPS number")->check(CLI::PositiveNumber);
    cmd_parser.add_option("-p,--point", point_size, "Set point size (pixels)")
        ->check(CLI::PositiveNumber);
    cmd_parser.add_option("-s,--speed", point_speed, "Set point speed (pixels/sec)")
        ->check(CLI::PositiveNumber);
}

SDL_AppResult ThisApp::init(int argc, char** argv) {
    const auto result = DumbApp::init(argc, argv);
    point_x = window_width / 2 - point_size / 2;
    point_y = window_height / 2 - point_size / 2;
    return result;
}

void ThisApp::update(float delta) {
    const auto kbd_state = SDL_GetKeyboardState(NULL);

    // clang-format off
    const auto up    = kbd_state[SDL_SCANCODE_UP];
    const auto right = kbd_state[SDL_SCANCODE_RIGHT];
    const auto down  = kbd_state[SDL_SCANCODE_DOWN];
    const auto left  = kbd_state[SDL_SCANCODE_LEFT];

    auto coeff_x = (right ? 1. : 0.) + (left ? -1. : 0.);
    auto coeff_y = (down  ? 1. : 0.) + (up   ? -1. : 0.);
    // clang-format on

    // Make it so it travels diagonally with about the same speed (instead of
    // sqrt(2) * linear speed). As a bonus, I can sort of understand now why
    // in games like this, you travel slower along the wall if you try to go
    // diagonally.
    const auto length = std::sqrt(coeff_x * coeff_x + coeff_y * coeff_y);
    if (length > 0.) {
        coeff_x = coeff_x / length;
        coeff_y = coeff_y / length;
    }

    const auto shift = point_speed * delta;
    const auto shift_x = coeff_x * shift;
    const auto shift_y = coeff_y * shift;

    point_x = std::clamp(point_x + shift_x, 0.f, window_width - point_size);
    point_y = std::clamp(point_y + shift_y, 0.f, window_height - point_size);
}

SDL_AppResult ThisApp::render() {
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, SDL_ALPHA_OPAQUE_FLOAT);
    SDL_RenderClear(renderer);

    SDL_FRect rect{
        .x = point_x,
        .y = point_y,
        .w = point_size,
        .h = point_size,
    };

    SDL_SetRenderDrawColorFloat(renderer, 0., 1.0, 0., SDL_ALPHA_OPAQUE_FLOAT);
    SDL_RenderFillRect(renderer, &rect);

    SDL_RenderPresent(renderer);
    return SDL_APP_CONTINUE;
}

SDL_AppResult ThisApp::iterate(float counter) {
    static float last_counter = 0;
    if (!last_counter)
        last_counter = counter;

    if ((counter - last_counter) < (1. / fps)) {
        return SDL_APP_CONTINUE;
    }

    const auto delta = counter - last_counter;
    last_counter = counter;

    update(delta);
    return render();
}

App* App::get() {
    static ThisApp instance;
    return &instance;
}
