#include "game.hpp"
#include "components.hpp"
#include "systems.hpp"
#include <raylib.h>

Game::Game() {
    InitWindow(screen_width, screen_height, "Modern Pong");
    SetTargetFPS(GetMonitorRefreshRate(GetCurrentMonitor()));
    m_board_texture = get_texture("assets/fancy-court.png");
    initialize_entities();
}

Game::~Game() {
    for (auto &[path, texture] : m_texture_cache)
        UnloadTexture(texture);
    UnloadTexture(m_board_texture);
    CloseWindow();
}

void Game::initialize_entities() noexcept {
    Texture2D paddle1_tex = get_texture("assets/fancy-paddle-green.png");
    Texture2D paddle2_tex = get_texture("assets/fancy-paddle-blue.png");
    Texture2D ball_tex = get_texture("assets/fancy-ball.png");
    // 1. Ceiling Wall Entity
    m_ceiling = m_registry.CreateEntity();
    m_registry.transforms.assign(m_ceiling, TransformComponent{.position = {0.0f, -10.0f}});
    m_registry.colliders.assign(m_ceiling, ColliderComponent{.tag = ColliderTag::HorizontalWall,
                                                             .size = {screen_width, 10.0f}});

    // 2. Floor Wall Entity
    m_floor = m_registry.CreateEntity();
    m_registry.transforms.assign(m_floor, TransformComponent{.position = {0.0f, screen_height}});
    m_registry.colliders.assign(m_floor, ColliderComponent{.tag = ColliderTag::HorizontalWall,
                                                           .size = {screen_width, 10.0f}});

    // 3. Left Goal Wall
    m_left_goal = m_registry.CreateEntity();
    m_registry.transforms.assign(m_left_goal, TransformComponent{.position = {-10.0f, 0.0f}});
    m_registry.colliders.assign(m_left_goal, ColliderComponent{.tag = ColliderTag::LeftGoal,
                                                               .size = {10.0f, screen_height}});

    // 4. Right Goal Wall
    m_right_goal = m_registry.CreateEntity();
    m_registry.transforms.assign(m_right_goal,
                                 TransformComponent{.position = {screen_width, 0.0f}});
    m_registry.colliders.assign(m_right_goal, ColliderComponent{.tag = ColliderTag::RightGoal,
                                                                .size = {10.0f, screen_height}});
    // Player 1
    m_player1_paddle = m_registry.CreateEntity();
    m_registry.transforms.assign(m_player1_paddle, TransformComponent{{
                                                                          20.0f,
                                                                          screen_height / 2 - 40.0f,

                                                                      },
                                                                      {15, 80}});
    m_registry.velocities.assign(m_player1_paddle, VelocityComponent{{0, 0}, 400});
    m_registry.inputs.assign(m_player1_paddle, InputComponent{Team::Player1});
    m_registry.renders.assign(m_player1_paddle, RenderComponent{RenderShape::Rectangle, RED});
    m_registry.colliders.assign(m_player1_paddle, ColliderComponent{ColliderTag::Paddle, {15, 80}});
    m_registry.sprites.assign(m_player1_paddle,
                              SpriteComponent{paddle1_tex,
                                              {0, 0, static_cast<float>(paddle1_tex.width),
                                               static_cast<float>(paddle1_tex.height)}});

    // Player 2
    m_player2_paddle = m_registry.CreateEntity();
    m_registry.transforms.assign(m_player2_paddle, TransformComponent{{
                                                                          screen_width - 35,
                                                                          screen_height / 2 - 40.0f,

                                                                      },
                                                                      {15, 80}});
    m_registry.velocities.assign(m_player2_paddle, VelocityComponent{{0, 0}, 400});
    m_registry.inputs.assign(m_player2_paddle, InputComponent{Team::Player2});
    m_registry.renders.assign(m_player2_paddle, RenderComponent{RenderShape::Rectangle, BLUE});
    m_registry.colliders.assign(m_player2_paddle, ColliderComponent{ColliderTag::Paddle, {15, 80}});
    m_registry.sprites.assign(m_player2_paddle,
                              SpriteComponent{paddle2_tex,
                                              {0, 0, static_cast<float>(paddle2_tex.width),
                                               static_cast<float>(paddle2_tex.height)}});

    m_ball = m_registry.CreateEntity();
    m_registry.transforms.assign(m_ball, TransformComponent{{
                                                                screen_width / 2,
                                                                screen_height / 2,
                                                            },
                                                            {8, 8}});
    m_registry.velocities.assign(m_ball, VelocityComponent{{-300.0f, 120}, 0});
    m_registry.renders.assign(m_ball, RenderComponent{RenderShape::Circle, GREEN});
    m_registry.colliders.assign(m_ball, ColliderComponent{ColliderTag::Ball, {8, 8}, true});
    m_registry.sprites.assign(m_ball, SpriteComponent{ball_tex,
                                                      {0, 0, static_cast<float>(ball_tex.width),
                                                       static_cast<float>(ball_tex.height)}});
}

void Game::reset_ball() noexcept {
    auto ball_transform = m_registry[m_ball, TransformTag{}];
    auto ball_velocity = m_registry[m_ball, VelocityTag{}];

    if (ball_transform && ball_velocity) {
        auto *transform = *ball_transform;
        auto *velocity = *ball_velocity;

        transform->position = Vector2{screen_width / 2, screen_height / 2};

        float serve_direction = (velocity->velocity.x > 0.0f) ? -300.0f : 300.0f;
        velocity->velocity = Vector2{serve_direction, 120};
    }
}

void Game::update(float dt) noexcept {
    switch (m_current_state) {
    case GameState::TitleScreen:
        if (IsKeyPressed(KEY_ENTER)) {
            m_player1_score = 0;
            m_player2_score = 0;
            reset_ball();
            m_current_state = GameState::GamePlay;
        }
        break;
    case GameState::GamePlay:
        if (IsKeyPressed(KEY_P)) {
            m_current_state = GameState::Paused;
            return;
        }

        InputSystem(m_registry, screen_height);
        MovementSystem(m_registry, dt);

        if (RoundResult outcome = CollisionSystem(m_registry, m_player1_score, m_player2_score,
                                                  screen_width, screen_height);
            outcome != RoundResult::None) {
            if (outcome == RoundResult::Player1Scored)
                m_player1_score++;
            else if (outcome == RoundResult::Player2Scored)
                m_player2_score++;

            reset_ball();
        }

        if (m_player1_score >= winning_score) {
            m_winner_text = "PLAYER 1 WINS!";
            m_current_state = GameState::GameOver;
        } else if (m_player2_score >= winning_score) {
            m_winner_text = "PLAYER 2 WINS";
            m_current_state = GameState::GameOver;
        }
        break;
    case GameState::Paused:
        if (IsKeyPressed(KEY_P))
            m_current_state = GameState::GamePlay;
        break;
    case GameState::GameOver:
        if (IsKeyPressed(KEY_ENTER))
            m_current_state = GameState::TitleScreen;
        break;
    }
}

void Game::render() noexcept {
    BeginDrawing();
    ClearBackground(BLACK);
    DrawTexturePro(m_board_texture,
                   Rectangle{0, 0, static_cast<float>(m_board_texture.width),
                             static_cast<float>(m_board_texture.height)},
                   Rectangle{0, 0, screen_width, screen_height}, Vector2{0, 0}, 0, WHITE);

    switch (m_current_state) {
    case GameState::TitleScreen:
        render_title_screen();
        break;
    case GameState::GamePlay:
        render_gameplay();
        break;
    case GameState::Paused:
        render_paused_screen();
        break;
    case GameState::GameOver:
        render_gameover_screen();
        break;
    }

    EndDrawing();
}

void Game::render_title_screen() const noexcept {
    DrawText("ECS PONG", static_cast<int>(screen_width) / 2 - MeasureText("ECS PONG", 50) / 2, 120,
             50, WHITE);
    DrawText("PRESS [ENTER] TO START",
             static_cast<int>(screen_width) / 2 - MeasureText("PRESS [ENTER] TO START", 20) / 2,
             250, 20, LIGHTGRAY);
}

void Game::render_gameplay() noexcept {

    RenderSystem(m_registry);

    DrawText(TextFormat("%i", m_player1_score), screen_width / 4, 20, 40, WHITE);
    DrawText(TextFormat("%i", m_player2_score), (screen_width / 4) * 3, 20, 40, WHITE);
}

void Game::render_paused_screen() const noexcept {
    DrawText("GAME PAUSED", static_cast<int>(screen_width) / 2 - MeasureText("GAME PAUSED", 40) / 2,
             180, 40, WHITE);
}

void Game::render_gameover_screen() const noexcept {
    DrawText(m_winner_text.c_str(),
             static_cast<int>(screen_width) / 2 - MeasureText(m_winner_text.c_str(), 40) / 2, 150,
             40, GOLD);
    DrawText("PRESS [ENTER] FOR MAIN MENU",
             static_cast<int>(screen_width) / 2 -
                 MeasureText("PRESS [ENTER] FOR MAIN MENU", 20) / 2,
             250, 20, LIGHTGRAY);
}

void Game::run() noexcept {
    while (!WindowShouldClose()) {
        update(GetFrameTime());
        render();
    }
}

Texture2D Game::get_texture(const std::string &file_path) noexcept {
    if (m_texture_cache.contains(file_path))
        return m_texture_cache[file_path];

    Texture2D texture = LoadTexture(file_path.c_str());
    m_texture_cache[file_path] = texture;
    return texture;
}