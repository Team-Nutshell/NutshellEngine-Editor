#pragma once
#include "component.h"

struct Rigidbody : public Component {
	Rigidbody() : Component(ComponentType::Rigidbody) {}

	bool isStatic = false;
	bool isAffectedByConstants = true;
	bool isRotationLocked = false;
	float mass = 1.0f;
	float inertia = 1.0f;
	float restitution = 0.0f;
	float staticFriction = 0.0f;
	float dynamicFriction = 0.0f;
	bool interpolatesRender = true;

	nlohmann::json toJson() const {
		nlohmann::json j;
		j["isStatic"] = isStatic;
		j["isAffectedByConstants"] = isAffectedByConstants;
		j["isRotationLocked"] = isRotationLocked;
		j["mass"] = mass;
		j["inertia"] = inertia;
		j["restitution"] = restitution;
		j["staticFriction"] = staticFriction;
		j["dynamicFriction"] = dynamicFriction;
		j["interpolatesRender"] = interpolatesRender;

		return j;
	}

	static Rigidbody fromJson(const nlohmann::json& j) {
		Rigidbody rigidbody;
		if (j.contains("isStatic")) {
			rigidbody.isStatic = j["isStatic"];
		}
		if (j.contains("isAffectedByConstants")) {
			rigidbody.isAffectedByConstants = j["isAffectedByConstants"];
		}
		if (j.contains("isRotationLocked")) {
			rigidbody.isRotationLocked = j["isRotationLocked"];
		}
		if (j.contains("mass")) {
			rigidbody.mass = j["mass"];
		}
		if (j.contains("inertia")) {
			rigidbody.inertia = j["inertia"];
		}
		if (j.contains("restitution")) {
			rigidbody.restitution = j["restitution"];
		}
		if (j.contains("staticFriction")) {
			rigidbody.staticFriction = j["staticFriction"];
		}
		if (j.contains("dynamicFriction")) {
			rigidbody.dynamicFriction = j["dynamicFriction"];
		}
		if (j.contains("interpolatesRender")) {
			rigidbody.interpolatesRender = j["interpolatesRender"];
		}

		return rigidbody;
	}
};