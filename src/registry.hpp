#pragma once
#include "components.hpp"
#include <cstddef>
#include <expected>
#include <optional>
#include <vector>

using Entity = std::size_t;
constexpr size_t MAX_ENTITIES = 32;

enum class ECSError { EntityOutOfBounds, ComponentNotFound };

template <Component T> class ComponentPool {
  private:
    std::vector<std::optional<T>> m_data;

  public:
    ComponentPool() { m_data.resize(MAX_ENTITIES); }

    void assign(Entity entity, T component) noexcept {
        if (entity < m_data.size())
            m_data[entity] = component;
    }

    [[nodiscard]] std::expected<T *, ECSError> get(Entity entity) noexcept {
        if (entity >= m_data.size())
            return std::unexpected(ECSError::EntityOutOfBounds);
        if (!m_data[entity].has_value())
            return std::unexpected(ECSError::ComponentNotFound);
        return &(*m_data[entity]);
    }

    [[nodiscard]] bool has(Entity entity) const noexcept {
        return entity < m_data.size() && m_data[entity].has_value();
    }
};

struct ECSRegistry {
    Entity entity_counter{0};

    ComponentPool<TransformComponent> transforms;
    ComponentPool<VelocityComponent> velocities;
    ComponentPool<InputComponent> inputs;
    ComponentPool<RenderComponent> renders;
    ComponentPool<SpriteComponent> sprites;
    ComponentPool<ColliderComponent> colliders;

    [[nodiscard]] Entity CreateEntity() noexcept { return entity_counter++; }

    [[nodiscard]] decltype(auto) operator[](Entity e, TransformTag) noexcept {
        return transforms.get(e);
    };
    [[nodiscard]] decltype(auto) operator[](Entity e, VelocityTag) noexcept {
        return velocities.get(e);
    };
    [[nodiscard]] decltype(auto) operator[](Entity e, InputTag) noexcept { return inputs.get(e); };
    [[nodiscard]] decltype(auto) operator[](Entity e, RenderTag) noexcept {
        return renders.get(e);
    };
    [[nodiscard]] decltype(auto) operator[](Entity e, SpriteTag) noexcept {
        return sprites.get(e);
    };
};