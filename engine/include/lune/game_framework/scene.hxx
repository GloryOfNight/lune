#pragma once

#include "lune/core/gltf.hxx"
#include "lune/game_framework/entities/entity.hxx"
#include "lune/game_framework/systems/system.hxx"
#include "lune/vulkan/vulkan_core.hxx"

#include "system_graph.hxx"

#include <entt/entity/registry.hpp>
#include <map>
#include <memory>
#include <set>
#include <unordered_map>

namespace lune
{
	using Registry = entt::registry;
	using EntityId = entt::entity;

	class Entity
	{
	public:
		Entity(EntityId entity, Registry& registry)
			: mEntity{entity}
			, mRegistry{&registry}
		{
		}

		template <typename Component, typename... Args>
		Component& Add(Args&&... args)
		{
			return mRegistry->emplace<Component>(mEntity, std::forward<Args>(args)...);
		}

		template <typename Component>
		Component& Get()
		{
			return mRegistry->get<Component>(mEntity);
		}

		template <typename Component>
		const Component& Get() const
		{
			return mRegistry->get<Component>(mEntity);
		}

		template <typename Component>
		bool Has() const
		{
			return mRegistry->all_of<Component>(mEntity);
		}

		template <typename Component>
		void Remove()
		{
			mRegistry->remove<Component>(mEntity);
		}

		explicit operator bool() const
		{
			return mRegistry != nullptr && mRegistry->valid(mEntity);
		}

		EntityId id() const
		{
			return mEntity;
		}

	private:
		EntityId mEntity{};
		Registry* mRegistry{};
	};

	class Scene
	{
	public:
		Scene() = default;
		Scene(const Scene&) = delete;
		Scene(Scene&&) = default;
		virtual ~Scene() = default;

		[[nodiscard]] Entity createEntity()
		{
			return Entity(mRegistry.create(), mRegistry);
		}

		void destroyEntity(Entity entity)
		{
			mRegistry.destroy(entity.id());
		}

		[[nodiscard]] bool isValid(Entity entity) const
		{
			return mRegistry.valid(entity.id());
		}

		Registry& getRegistry()
		{
			return mRegistry;
		}

		const Registry& getRegistry() const
		{
			return mRegistry;
		}

	private:
		Registry mRegistry{};
	};
} // namespace lune