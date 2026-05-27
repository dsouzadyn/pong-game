#pragma once

#include "registry.hpp"

enum class RoundResult { None, Player1Scored, Player2Scored };

void MovementSystem(ECSRegistry &registry, float dt) noexcept;

void InputSystem(ECSRegistry &registry, float screen_height) noexcept;
RoundResult CollisionSystem(ECSRegistry &registry, int &player1_score, int &player2_score,
                            float screen_width, float screen_height) noexcept;
void RenderSystem(ECSRegistry &registry) noexcept;
