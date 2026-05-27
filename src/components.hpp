#pragma once
#include <raylib.h>
#include <type_traits>

template <typename T>
concept Component = std::is_trivially_copyable_v<T> && std::is_standard_layout_v<T>;

template <typename T>
concept FrameTime = std::is_floating_point_v<T>;

struct TransformTag {};
struct VelocityTag {};
struct InputTag {};
struct RenderTag {};
struct SpriteTag {};

enum class ColliderTag { Ball, Paddle, LeftGoal, RightGoal, HorizontalWall };

struct TransformComponent {
    Vector2 position;
    Vector2 size;
};
struct VelocityComponent {
    Vector2 velocity;
    float speed;
};
struct ColliderComponent {
    ColliderTag tag;
    Vector2 size;
    bool isCircle{false};
};
struct SpriteComponent {
    Texture2D texture;
    Rectangle source_rect;
    Color tint{WHITE};
};

enum class Team { Player1, Player2, None };
struct InputComponent {
    Team player_team;
};

enum class RenderShape { Rectangle, Circle };
struct RenderComponent {
    RenderShape shape;
    Color color;
};

enum class GameState { TitleScreen, GamePlay, Paused, GameOver };