#pragma once

#include "components.hpp"
#include "registry.hpp"
#include <raylib.h>
#include <string>
#include <unordered_map>
class Game {
  private:
    static constexpr float screen_width = 800;
    static constexpr float screen_height = 450;
    static constexpr int winning_score = 5;

    ECSRegistry m_registry;
    int m_player1_score{0};
    int m_player2_score{0};

    Entity m_ceiling{0};
    Entity m_floor{0};
    Entity m_left_goal{0};
    Entity m_right_goal{0};

    Entity m_player1_paddle{0};
    Entity m_player2_paddle{0};

    Entity m_ball{0};

    std::unordered_map<std::string, Texture2D> m_texture_cache;

    Texture2D m_board_texture;

    GameState m_current_state{GameState::TitleScreen};
    std::string m_winner_text{""};

  public:
    Game();
    ~Game();

    Game(const Game &) = delete;
    Game operator=(const Game &) = delete;

    void run() noexcept;

  private:
    Texture2D get_texture(const std::string &file_path) noexcept;
    void initialize_entities() noexcept;
    void reset_ball() noexcept;

    void update(float dt) noexcept;
    void render() noexcept;

    void render_title_screen() const noexcept;
    void render_gameplay() noexcept;
    void render_paused_screen() const noexcept;
    void render_gameover_screen() const noexcept;
};