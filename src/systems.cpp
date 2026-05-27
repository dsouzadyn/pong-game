#include "systems.hpp"
#include "components.hpp"
#include "registry.hpp"
#include <cmath>
#include <cstdlib>
#include <raylib.h>

void MovementSystem(ECSRegistry &registry, float dt) noexcept {
    for (Entity e = 0; e < registry.entity_counter; ++e) {
        auto transform_res = registry[e, TransformTag{}];
        auto velocity_res = registry[e, VelocityTag{}];

        if (transform_res && velocity_res) {
            auto *transform = *transform_res;
            auto *velocity = *velocity_res;

            transform->position.x += velocity->velocity.x * static_cast<float>(dt);
            transform->position.y += velocity->velocity.y * static_cast<float>(dt);
        }
    }
}

void InputSystem(ECSRegistry &registry, float screen_height) noexcept {
    for (Entity e = 0; e < registry.entity_counter; ++e) {
        auto input_res = registry[e, InputTag{}];
        auto transform_res = registry[e, TransformTag{}];
        auto velocity_res = registry[e, VelocityTag{}];

        if (input_res && transform_res && velocity_res) {
            auto *input = *input_res;
            auto *transform = *transform_res;
            auto *velocity = *velocity_res;

            float direction_speed = 0.0f;

            if (input->player_team == Team::Player1) {
                if (IsKeyDown(KEY_W) && transform->position.y > 0.0f)
                    direction_speed = -velocity->speed;

                if (IsKeyDown(KEY_S) && transform->position.y < screen_height - transform->size.y)
                    direction_speed = velocity->speed;
            } else if (input->player_team == Team::Player2) {
                if (IsKeyDown(KEY_UP) && transform->position.y > 0.0f)
                    direction_speed = -velocity->speed;

                if (IsKeyDown(KEY_DOWN) &&
                    transform->position.y < screen_height - transform->size.y)
                    direction_speed = velocity->speed;
            }
            velocity->velocity.y = direction_speed;
        }
    }
}

RoundResult CollisionSystem(ECSRegistry &registry, int &player1_score, int &player2_score,
                            float screen_width, float screen_height) noexcept {
    for (Entity e1 = 0; e1 < registry.entity_counter; ++e1) {
        if (!registry.transforms.has(e1) || !registry.colliders.has(e1) ||
            !registry.velocities.has(e1))
            continue;

        auto *t1 = *registry.transforms.get(e1);
        auto *c1 = *registry.colliders.get(e1);
        auto *v1 = *registry.velocities.get(e1);

        for (Entity e2 = 0; e2 < registry.entity_counter; ++e2) {
            if (e1 == e2 || !registry.transforms.has(e2) || !registry.colliders.has(e2))
                continue;

            auto *t2 = *registry.transforms.get(e2);
            auto *c2 = *registry.colliders.get(e2);

            if (c1->isCircle && !c2->isCircle) {
                Rectangle target_rect{t2->position.x, t2->position.y, c2->size.x, c2->size.y};

                if (CheckCollisionCircleRec(t1->position, c1->size.x, target_rect)) {
                    if (c2->tag == ColliderTag::Paddle) {
                        v1->velocity.x = (t1->position.x < screen_width / 2.0f)
                                             ? std::abs(v1->velocity.x)
                                             : -std::abs(v1->velocity.x);
                        v1->velocity.y +=
                            (t1->position.y - (t2->position.y + c2->size.y / 2.0f)) * 2.0f;
                    } else if (c2->tag == ColliderTag::HorizontalWall) {
                        v1->velocity.y *= -1;
                    } else if (c2->tag == ColliderTag::LeftGoal) {
                        return RoundResult::Player2Scored;
                    } else if (c2->tag == ColliderTag::RightGoal) {
                        return RoundResult::Player1Scored;
                    }
                }
            }
        }
    }
    return RoundResult::None;
}

void RenderSystem(ECSRegistry &registry) noexcept {
    for (Entity e = 0; e < registry.entity_counter; ++e) {
        const auto transform_res = registry[e, TransformTag{}];
        const auto sprite_res = registry[e, SpriteTag{}];

        if (transform_res && sprite_res) {
            const auto *transform = *transform_res;
            const auto *sprite = *sprite_res;

            Rectangle dest_rect{
                transform->position.x,
                transform->position.y,
                (sprite->source_rect.width == sprite->source_rect.height) ? transform->size.x * 2.0f
                                                                          : transform->size.x,
                (sprite->source_rect.width == sprite->source_rect.height) ? transform->size.x * 2.0f
                                                                          : transform->size.y,
            };

            Vector2 origin{0, 0};

            DrawTexturePro(sprite->texture, sprite->source_rect, dest_rect, origin, 0,
                           sprite->tint);
        }
    }
}