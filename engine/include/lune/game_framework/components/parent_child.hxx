#pragma once

#include "lune/lune.hxx"

#include <set>

namespace lune
{
	struct ParentChildComponent
	{
		uint64 mParentId{};
		std::set<uint64> mChildren{};
	};
} // namespace lune