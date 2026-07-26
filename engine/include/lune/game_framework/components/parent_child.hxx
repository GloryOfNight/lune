#pragma once

#include "lune/lune.hxx"

#include <set>

namespace lune
{
	struct ParentChildComponent
	{
		EntityId mParentId{};
		std::set<EntityId> mChildren{};
	};
} // namespace lune