#pragma once
#include "../../resources/ntshengn_resources_physics.h"
#include <set>

namespace NtshEngn {

	struct Collidable {
		ColliderShape collider;
		std::set<std::string> excludedEntityGroups;
	};

}