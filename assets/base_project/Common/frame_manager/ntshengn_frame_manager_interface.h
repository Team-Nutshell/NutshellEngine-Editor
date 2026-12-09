#pragma once
#include <cstdint>

namespace NtshEngn {

	class FrameManagerInterface {
	public:
		virtual void update(float dt) = 0;

		virtual void wait(double frameStart) = 0;

		virtual void setMaxFPS(uint32_t maxFPS) = 0;
		virtual uint32_t getMaxFPS() = 0;

		virtual uint32_t getFPS() = 0;
	};

}