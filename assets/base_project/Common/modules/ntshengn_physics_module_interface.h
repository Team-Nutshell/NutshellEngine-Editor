#pragma once
#include "ntshengn_system_module_interface.h"
#include "../resources/ntshengn_resources_physics.h"
#include <vector>
#include <utility>
#include <unordered_map>

namespace NtshEngn {

	class PhysicsModuleInterface : public SystemModuleInterface {
	public:
		PhysicsModuleInterface() {}
		PhysicsModuleInterface(const std::string& name) : SystemModuleInterface(ModuleType::Physics, name) {}
		virtual ~PhysicsModuleInterface() {}

		// Returns an IntersectionInformation structure containing information about the intersection
		virtual IntersectionInformation intersect(const ColliderShape& collider1, const ColliderShape& collider2) = 0;
		
		// Returns a RaycastInformation structure containing information about the raycast
		virtual RaycastInformation raycast(const Math::vec3& rayOrigin, const Math::vec3& rayDirection, float tMin, float tMax, const ColliderShape& collider) = 0;
		// Returns a list of RaycastInformation structures containing information about the hit entities
		virtual std::vector<std::pair<Entity, RaycastInformation>> raycastAll(const Math::vec3& rayOrigin, const Math::vec3& rayDirection, float tMin, float tMax) = 0;

		// Sets the constant forces
		virtual void setConstantForces(const Math::vec3& constantForces) = 0;
		// Returns the constant forces
		virtual Math::vec3 getConstantForces() = 0;

		// Returns the entities render states
		virtual const std::unordered_map<Entity, PhysicsRenderState>& getRenderStates() = 0;

		// Sets the number of physics updates per second
		virtual void setPhysicsUpdatesPerSecond(uint32_t physicsUpdatesPerSecond) = 0;
		// Returns the number of physics updates per second
		virtual uint32_t getPhysicsUpdatesPerSecond() = 0;
	};

}