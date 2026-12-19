
hidScanInput();

u64 keys = hidKeysHeld(CONTROLLER_P1_AUTO);

if (keys & KEY_DLEFT) {
    playerX -= 6;
}

if (keys & KEY_DRIGHT) {
    playerX += 6;
}
struct Platform {
    float x, y;
    int w, h;
};

int main(int argc, char* argv[]) {
    SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMECONTROLLER);

    SDL_Window* window = SDL_CreateWindow(
        "CUSTOM JUMP",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        1280, 720,
        SDL_WINDOW_SHOWN
    );

    SDL_Renderer* renderer = SDL_CreateRenderer(
        window, -1, SDL_RENDERER_ACCELERATED
    );

    float playerX = 620;
    float playerY = 500;
    float velocity = -10;
    float camera = 0;
    int score = 0;
    bool running = true;

    std::vector<Platform> platforms;

    platforms.push_back({570, 620, 140, 18});

    for (int i = 0; i < 12; i++) {
        platforms.push_back({
            float(rand() % 1050),
            float(550 - i * 95),
            110, 18
        });
    }

    while (running) {
        SDL_Event event;

        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT)
                running = false;

            if (event.type == SDL_KEYDOWN &&
                event.key.keysym.sym == SDLK_ESCAPE)
                running = false;
        }

        
if (keys[SDL_SCANCODE_LEFT])
    playerX -= 6;

if (keys[SDL_SCANCODE_RIGHT])
    playerX += 6;
hidScanInput();

u64 keys = hidKeysHeld(CONTROLLER_P1_AUTO);

if (keys & KEY_DLEFT)
    playerX -= 6;

if (keys & KEY_DRIGHT)
    playerX += 6;


        playerY += velocity;
        velocity += 0.35f;

        if (playerX < -30) playerX = 1310;
        if (playerX > 1310) playerX = -30;

        for (auto& p : platforms) {
            if (velocity > 0 &&
                playerX + 20 > p.x &&
                playerX - 20 < p.x + p.w &&
                playerY + 25 >= p.y &&
                playerY + 25 <= p.y + p.h + velocity) {
                velocity = -11;
            }
        }

        if (playerY < 300) {
            float shift = 300 - playerY;
            playerY = 300;
            camera += shift;
            score += int(shift);

            for (auto& p : platforms) {
                p.y += shift;

                if (p.y > 730) {
                    p.y = -20;
                    p.x = rand() % 1100;
                }
            }
        }

        if (playerY > 750) {
            playerY = 500;
            velocity = -10;
            camera = 0;
            score = 0;

            for (auto& p : platforms)
                p.y += camera;
        }

        SDL_SetRenderDrawColor(renderer, 105, 195, 245, 255);
        SDL_RenderClear(renderer);

        // Clouds
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);

        for (int i = 0; i < 8; i++) {
            SDL_Rect cloud = {
                (i * 190 + 50) % 1200,
                (i * 110 + 30) % 700,
                90, 28
            };
            SDL_RenderFillRect(renderer, &cloud);
        }

        // Platforms
        for (auto& p : platforms) {
            SDL_Rect platform = {
                int(p.x), int(p.y), p.w, p.h
            };

            SDL_SetRenderDrawColor(renderer, 40, 190, 65, 255);
            SDL_RenderFillRect(renderer, &platform);
        }

        // Alien body
        SDL_SetRenderDrawColor(renderer, 80, 220, 100, 255);

        SDL_Rect body = {
            int(playerX - 20),
            int(playerY - 5),
            40, 42
        };

        SDL_RenderFillRect(renderer, &body);

        // Alien eyes
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);

        SDL_Rect eye1 = {
            int(playerX - 13), int(playerY + 5), 10, 12
        };

        SDL_Rect eye2 = {
            int(playerX + 3), int(playerY + 5), 10, 12
        };

        SDL_RenderFillRect(renderer, &eye1);
        SDL_RenderFillRect(renderer, &eye2);

        SDL_SetRenderDrawColor(renderer, 20, 20, 20, 255);

        SDL_Rect pupil1 = {
            int(playerX - 10), int(playerY + 9), 4, 6
        };

        SDL_Rect pupil2 = {
            int(playerX + 6), int(playerY + 9), 4, 6
        };

        SDL_RenderFillRect(renderer, &pupil1);
        SDL_RenderFillRect(renderer, &pupil2);

        SDL_RenderPresent(renderer);
        SDL_Delay(16);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}

