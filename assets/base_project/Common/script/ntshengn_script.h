#pragma once
#include "../resources/ntshengn_resources_scripting.h"
#include "../modules/ntshengn_graphics_module_interface.h"
#include "../modules/ntshengn_physics_module_interface.h"
#include "../modules/ntshengn_window_module_interface.h"
#include "../modules/ntshengn_audio_module_interface.h"
#include "../modules/ntshengn_platform_module_interface.h"
#include "../ecs/ntshengn_ecs_interface.h"
#include "../asset_manager/ntshengn_asset_manager_interface.h"
#include "../job_system/ntshengn_job_system_interface.h"
#include "../profiler/ntshengn_profiler_interface.h"
#include "../frame_manager/ntshengn_frame_manager_interface.h"
#include "../networking/ntshengn_networking_interface.h"
#include "../scene_manager/ntshengn_scene_manager_interface.h"
#include "../script/ntshengn_script_manager_interface.h"
#include <optional>

namespace NtshEngn {
	
	struct Script : public ScriptBase {
	public:
		virtual void init() = 0;
		virtual void update(float dt) = 0;
		virtual void destroy() = 0;

	protected:
		// Module Parameters
		template <typename T>
		void setParameter(ModuleInterface* module, const std::string& parameterName, T value) {
			if (!module) {
				return;
			}

			module->setParameter(parameterName, &value);
		}

		template <typename T>
		std::optional<T> getParameter(ModuleInterface* module, const std::string& parameterName) {
			if (!module) {
				return std::nullopt;
			}

			void* parameter = module->getParameter(parameterName);
			if (parameter) {
				return *static_cast<T*>(module->getParameter(parameterName));
			}

			return std::nullopt;
		}

		// Command Line
		const std::unordered_map<std::string, std::vector<std::string>>& getCommandLine() {
			return commandLine->get();
		}

		// Resources
		Model* createModel(const std::string& modelName) {
			return assetManager->createModel(modelName);
		}

		Model* loadModel(const std::string& filePath) {
			return assetManager->loadModel(filePath);
		}
		
		MeshID getMeshID(const Mesh& mesh) {
			if (!graphicsModule) {
				return NTSHENGN_MESH_UNKNOWN;
			}

			return graphicsModule->load(mesh);
		}

		void destroyModel(const std::string& modelName) {
			assetManager->destroyModel(modelName);
		}

		Model* findModelByName(const std::string& modelName) {
			return assetManager->findModelByName(modelName);
		}

		std::string getModelName(const Model* model) {
			return assetManager->getModelName(model);
		}

		std::vector<std::string> getModelNames() {
			return assetManager->getModelNames();
		}

		Material* createMaterial(const std::string& materialName) {
			return assetManager->createMaterial(materialName);
		}

		Material* loadMaterial(const std::string& filePath) {
			return assetManager->loadMaterial(filePath);
		}

		void destroyMaterial(const std::string& materialName) {
			assetManager->destroyMaterial(materialName);
		}

		Material* findMaterialByName(const std::string& materialName) {
			return assetManager->findMaterialByName(materialName);
		}

		std::string getMaterialName(const Material* material) {
			return assetManager->getMaterialName(material);
		}

		std::vector<std::string> getMaterialNames() {
			return assetManager->getMaterialNames();
		}

		Image* createImage(const std::string& imageName) {
			return assetManager->createImage(imageName);
		}

		Image* loadImage(const std::string& filePath) {
			return assetManager->loadImage(filePath);
		}

		ImageID getImageID(const Image& image) {
			if (!graphicsModule) {
				return NTSHENGN_IMAGE_UNKNOWN;
			}

			return graphicsModule->load(image);
		}

		void destroyImage(const std::string& imageName) {
			assetManager->destroyImage(imageName);
		}

		Image* findImageByName(const std::string& imageName) {
			return assetManager->findImageByName(imageName);
		}

		std::string getImageName(const Image* image) {
			return assetManager->getImageName(image);
		}

		std::vector<std::string> getImageNames() {
			return assetManager->getImageNames();
		}

		Font* createFont(const std::string& fontName) {
			return assetManager->createFont(fontName);
		}

		Font* loadFontBitmap(const std::string& filePath, float fontHeight) {
			return assetManager->loadFontBitmap(filePath, fontHeight);
		}

		Font* loadFontSDF(const std::string& filePath) {
			return assetManager->loadFontSDF(filePath);
		}

		FontID getFontID(const Font& font) {
			if (!graphicsModule) {
				return NTSHENGN_FONT_UNKNOWN;
			}

			return graphicsModule->load(font);
		}

		void destroyFont(const std::string& fontName) {
			assetManager->destroyFont(fontName);
		}

		Font* findFontByName(const std::string& fontName) {
			return assetManager->findFontByName(fontName);
		}

		std::string getFontName(const Font* font) {
			return assetManager->getFontName(font);
		}

		std::vector<std::string> getFontNames() {
			return assetManager->getFontNames();
		}

		Sound* createSound(const std::string& soundName) {
			return assetManager->createSound(soundName);
		}

		Sound* loadSound(const std::string& filePath) {
			return assetManager->loadSound(filePath);
		}

		SoundID getSoundID(const Sound& sound) {
			if (!audioModule) {
				return NTSHENGN_SOUND_UNKNOWN;
			}

			return audioModule->load(sound);
		}

		void destroySound(const std::string& soundName) {
			assetManager->destroySound(soundName);
		}

		Sound* findSoundByName(const std::string& soundName) {
			return assetManager->findSoundByName(soundName);
		}

		std::string getSoundName(const Sound* sound) {
			return assetManager->getSoundName(sound);
		}

		std::vector<std::string> getSoundNames() {
			return assetManager->getSoundNames();
		}

		Animation* createAnimation(const std::string& animationName) {
			return assetManager->createAnimation(animationName);
		}

		void destroyAnimation(const std::string& animationName) {
			assetManager->destroyAnimation(animationName);
		}

		Animation* findAnimationByName(const std::string& animationName) {
			return assetManager->findAnimationByName(animationName);
		}

		std::string getAnimationName(const Animation* animation) {
			return assetManager->getAnimationName(animation);
		}

		std::vector<std::string> getAnimationNames() {
			return assetManager->getAnimationNames();
		}

		// Scenes
		void goToScene(const std::string& filePath) {
			destroyParticles();
			sceneManager->goToScene(filePath);
		}

		std::string getCurrentScenePath() {
			return sceneManager->getCurrentScenePath();
		}

		void createEntitiesFromScene(const std::string& filePath) {
			sceneManager->createEntitiesFromScene(filePath);
		}

		// ECS
		Entity createEntity(const std::string& name = "") {
			if (!name.empty()) {
				return ecs->createEntity(name);
			}

			return ecs->createEntity();
		}

		void destroyEntity(Entity entity) {
			ecs->destroyEntity(entity);
		}

		void destroyAllEntities() {
			ecs->destroyAllEntities();
		}

		void destroyNonPersistentEntities() {
			ecs->destroyNonPersistentEntities();
		}

		bool entityExists(Entity entity) {
			return ecs->entityExists(entity);
		}

		const std::set<Entity>& getEntities() {
			return ecs->getEntities();
		}

		void setEntityName(Entity entity, const std::string& name) {
			ecs->setEntityName(entity, name);
		}

		bool entityHasName(Entity entity) {
			return ecs->entityHasName(entity);
		}

		std::string getEntityName(Entity entity) {
			return ecs->getEntityName(entity);
		}

		Entity findEntityByName(const std::string& name) {
			return ecs->findEntityByName(name);
		}

		void setEntityPersistence(Entity entity, bool persistent) {
			return ecs->setEntityPersistence(entity, persistent);
		}

		bool isEntityPersistent(Entity entity) {
			return ecs->isEntityPersistent(entity);
		}

		void addEntityToEntityGroup(Entity entity, const std::string& entityGroupName) {
			ecs->addEntityToEntityGroup(entity, entityGroupName);
		}

		void removeEntityFromEntityGroup(Entity entity, const std::string& entityGroupName) {
			ecs->removeEntityFromEntityGroup(entity, entityGroupName);
		}

		bool entityGroupExists(const std::string& entityGroupName) {
			return ecs->entityGroupExists(entityGroupName);
		}

		bool isEntityInEntityGroup(Entity entity, const std::string& entityGroupName) {
			return ecs->isEntityInEntityGroup(entity, entityGroupName);
		}

		std::set<Entity> getEntitiesInEntityGroup(const std::string& entityGroupName) {
			return ecs->getEntitiesInEntityGroup(entityGroupName);
		}

		std::set<std::string> getEntityGroupsOfEntity(Entity entity) {
			return ecs->getEntityGroupsOfEntity(entity);
		}

		template <typename T>
		void addEntityComponent(Entity entity, T component) {
			ecs->addComponent(entity, component);
		}

		template <typename T>
		void removeEntityComponent(Entity entity) {
			ecs->removeComponent<T>(entity);
		}

		template <typename T>
		bool hasEntityComponent(Entity entity) {
			return ecs->hasComponent<T>(entity);
		}

		template <typename T>
		T& getEntityComponent(Entity entity) {
			return ecs->getComponent<T>(entity);
		}

		// Input
		InputState getKeyState(InputKeyboardKey key, WindowID windowID = NTSHENGN_WINDOW_UNKNOWN) {
			if (!windowModule) {
				return NtshEngn::InputState::None;
			}

			if (windowID == NTSHENGN_WINDOW_UNKNOWN) {
				windowID = windowModule->getMainWindowID();
			}

			return windowModule->getKeyState(windowID, key);
		}

		InputState getMouseButtonState(InputMouseButton mouseButton, WindowID windowID = NTSHENGN_WINDOW_UNKNOWN) {
			if (!windowModule) {
				return NtshEngn::InputState::None;
			}

			if (windowID == NTSHENGN_WINDOW_UNKNOWN) {
				windowID = windowModule->getMainWindowID();
			}

			return windowModule->getMouseButtonState(windowID, mouseButton);
		}

		void setCursorPosition(int x, int y, WindowID windowID = NTSHENGN_WINDOW_UNKNOWN) {
			if (!windowModule) {
				return;
			}

			if (windowID == NTSHENGN_WINDOW_UNKNOWN) {
				windowID = windowModule->getMainWindowID();
			}

			windowModule->setCursorPosition(windowID, x, y);
		}

		int getCursorPositionX(WindowID windowID = NTSHENGN_WINDOW_UNKNOWN) {
			if (!windowModule) {
				return 0;
			}

			if (windowID == NTSHENGN_WINDOW_UNKNOWN) {
				windowID = windowModule->getMainWindowID();
			}

			return windowModule->getCursorPositionX(windowID);
		}

		int getCursorPositionY(WindowID windowID = NTSHENGN_WINDOW_UNKNOWN) {
			if (!windowModule) {
				return 0;
			}

			if (windowID == NTSHENGN_WINDOW_UNKNOWN) {
				windowID = windowModule->getMainWindowID();
			}

			return windowModule->getCursorPositionY(windowID);
		}

		float getMouseScrollOffsetX(WindowID windowID = NTSHENGN_WINDOW_UNKNOWN) {
			if (!windowModule) {
				return 0.0f;
			}

			if (windowID == NTSHENGN_WINDOW_UNKNOWN) {
				windowID = windowModule->getMainWindowID();
			}

			return windowModule->getMouseScrollOffsetX(windowID);
		}

		float getMouseScrollOffsetY(WindowID windowID = NTSHENGN_WINDOW_UNKNOWN) {
			if (!windowModule) {
				return 0.0f;
			}

			if (windowID == NTSHENGN_WINDOW_UNKNOWN) {
				windowID = windowModule->getMainWindowID();
			}

			return windowModule->getMouseScrollOffsetY(windowID);
		}

		void setCursorVisibility(bool visible, WindowID windowID = NTSHENGN_WINDOW_UNKNOWN) {
			if (!windowModule) {
				return;
			}

			if (windowID == NTSHENGN_WINDOW_UNKNOWN) {
				windowID = windowModule->getMainWindowID();
			}

			windowModule->setCursorVisibility(windowID, visible);
		}

		bool isCursorVisible(WindowID windowID = NTSHENGN_WINDOW_UNKNOWN) {
			if (!windowModule) {
				return false;
			}

			if (windowID == NTSHENGN_WINDOW_UNKNOWN) {
				windowID = windowModule->getMainWindowID();
			}

			return windowModule->isCursorVisible(windowID);
		}

		std::vector<GamepadID> getConnectedGamepads() {
			if (!windowModule) {
				return {};
			}

			return windowModule->getConnectedGamepads();
		}

		InputState getGamepadButtonState(GamepadID gamepadID, InputGamepadButton button) {
			if (!windowModule) {
				return NtshEngn::InputState::None;
			}

			return windowModule->getGamepadButtonState(gamepadID, button);
		}

		float getGamepadStickAxisX(GamepadID gamepadID, InputGamepadStick stick) {
			if (!windowModule) {
				return 0.0f;
			}

			return windowModule->getGamepadStickAxisX(gamepadID, stick);
		}

		float getGamepadStickAxisY(GamepadID gamepadID, InputGamepadStick stick) {
			if (!windowModule) {
				return 0.0f;
			}

			return windowModule->getGamepadStickAxisY(gamepadID, stick);
		}

		float getGamepadLeftTrigger(GamepadID gamepadID) {
			if (!windowModule) {
				return 0.0f;
			}

			return windowModule->getGamepadLeftTrigger(gamepadID);
		}

		float getGamepadRightTrigger(GamepadID gamepadID) {
			if (!windowModule) {
				return 0.0f;
			}

			return windowModule->getGamepadRightTrigger(gamepadID);
		}

		std::string getGamepadName(GamepadID gamepadID) {
			if (!windowModule) {
				return "";
			}

			return windowModule->getGamepadName(gamepadID);
		}

		// Windows
		WindowID openWindow(int width, int height, const std::string& title) {
			if (!windowModule) {
				return NTSHENGN_WINDOW_UNKNOWN;
			}

			return windowModule->openWindow(width, height, title);
		}

		bool isWindowOpen(WindowID windowID = NTSHENGN_WINDOW_UNKNOWN) {
			if (!windowModule) {
				return false;
			}

			if (windowID == NTSHENGN_WINDOW_UNKNOWN) {
				windowID = windowModule->getMainWindowID();
			}

			return windowModule->isWindowOpen(windowID);
		}

		void closeWindow(WindowID windowID = NTSHENGN_WINDOW_UNKNOWN) {
			if (!windowModule) {
				return;
			}

			if (windowID == NTSHENGN_WINDOW_UNKNOWN) {
				windowID = windowModule->getMainWindowID();
			}

			windowModule->closeWindow(windowID);
		}

		WindowID getMainWindowID() {
			if (!windowModule) {
				return NTSHENGN_WINDOW_UNKNOWN;
			}

			return windowModule->getMainWindowID();
		}

		size_t windowCount() {
			if (!windowModule) {
				return 0;
			}

			return windowModule->windowCount();
		}

		void setWindowSize(int width, int height, WindowID windowID = NTSHENGN_WINDOW_UNKNOWN) {
			if (!windowModule) {
				return;
			}

			if (windowID == NTSHENGN_WINDOW_UNKNOWN) {
				windowID = windowModule->getMainWindowID();
			}

			windowModule->setWindowSize(windowID, width, height);
		}

		int getWindowWidth(WindowID windowID = NTSHENGN_WINDOW_UNKNOWN) {
			if (!windowModule) {
				return 0;
			}

			if (windowID == NTSHENGN_WINDOW_UNKNOWN) {
				windowID = windowModule->getMainWindowID();
			}

			return windowModule->getWindowWidth(windowID);
		}

		int getWindowHeight(WindowID windowID = NTSHENGN_WINDOW_UNKNOWN) {
			if (!windowModule) {
				return 0;
			}

			if (windowID == NTSHENGN_WINDOW_UNKNOWN) {
				windowID = windowModule->getMainWindowID();
			}

			return windowModule->getWindowHeight(windowID);
		}
		
		void setWindowPosition(int x, int y, WindowID windowID = NTSHENGN_WINDOW_UNKNOWN) {
			if (!windowModule) {
				return;
			}

			if (windowID == NTSHENGN_WINDOW_UNKNOWN) {
				windowID = windowModule->getMainWindowID();
			}

			windowModule->setWindowPosition(windowID, x, y);
		}

		int getWindowPositionX(WindowID windowID = NTSHENGN_WINDOW_UNKNOWN) {
			if (!windowModule) {
				return 0;
			}

			if (windowID == NTSHENGN_WINDOW_UNKNOWN) {
				windowID = windowModule->getMainWindowID();
			}

			return windowModule->getWindowPositionX(windowID);
		}

		int getWindowPositionY(WindowID windowID = NTSHENGN_WINDOW_UNKNOWN) {
			if (!windowModule) {
				return 0;
			}

			if (windowID == NTSHENGN_WINDOW_UNKNOWN) {
				windowID = windowModule->getMainWindowID();
			}

			return windowModule->getWindowPositionY(windowID);
		}

		void setWindowFullscreen(bool fullscreen, WindowID windowID = NTSHENGN_WINDOW_UNKNOWN) {
			if (!windowModule) {
				return;
			}

			if (windowID == NTSHENGN_WINDOW_UNKNOWN) {
				windowID = windowModule->getMainWindowID();
			}

			windowModule->setWindowFullscreen(windowID, fullscreen);
		}

		bool isWindowFullscreen(WindowID windowID = NTSHENGN_WINDOW_UNKNOWN) {
			if (!windowModule) {
				return false;
			}

			if (windowID == NTSHENGN_WINDOW_UNKNOWN) {
				windowID = windowModule->getMainWindowID();
			}

			return windowModule->isWindowFullscreen(windowID);
		}

		void setWindowBorderless(bool borderless, WindowID windowID = NTSHENGN_WINDOW_UNKNOWN) {
			if (!windowModule) {
				return;
			}

			if (windowID == NTSHENGN_WINDOW_UNKNOWN) {
				windowID = windowModule->getMainWindowID();
			}

			windowModule->setWindowBorderless(windowID, borderless);
		}

		bool isWindowBorderless(WindowID windowID = NTSHENGN_WINDOW_UNKNOWN) {
			if (!windowModule) {
				return false;
			}

			if (windowID == NTSHENGN_WINDOW_UNKNOWN) {
				windowID = windowModule->getMainWindowID();
			}

			return windowModule->isWindowBorderless(windowID);
		}

		void setWindowResizable(bool resizable, WindowID windowID = NTSHENGN_WINDOW_UNKNOWN) {
			if (!windowModule) {
				return;
			}

			if (windowID == NTSHENGN_WINDOW_UNKNOWN) {
				windowID = windowModule->getMainWindowID();
			}

			windowModule->setWindowResizable(windowID, resizable);
		}

		bool isWindowResizable(WindowID windowID = NTSHENGN_WINDOW_UNKNOWN) {
			if (!windowModule) {
				return false;
			}

			if (windowID == NTSHENGN_WINDOW_UNKNOWN) {
				windowID = windowModule->getMainWindowID();
			}

			return windowModule->isWindowResizable(windowID);
		}

		void setWindowOpacity(float opacity, WindowID windowID = NTSHENGN_WINDOW_UNKNOWN) {
			if (!windowModule) {
				return;
			}

			if (windowID == NTSHENGN_WINDOW_UNKNOWN) {
				windowID = windowModule->getMainWindowID();
			}

			windowModule->setWindowOpacity(windowID, opacity);
		}

		float getWindowOpacity(WindowID windowID = NTSHENGN_WINDOW_UNKNOWN) {
			if (!windowModule) {
				return false;
			}

			if (windowID == NTSHENGN_WINDOW_UNKNOWN) {
				windowID = windowModule->getMainWindowID();
			}

			return windowModule->getWindowOpacity(windowID);
		}

		std::vector<std::string> getWindowDroppedFiles(WindowID windowID = NTSHENGN_WINDOW_UNKNOWN) {
			if (!windowModule) {
				return std::vector<std::string>();
			}

			if (windowID == NTSHENGN_WINDOW_UNKNOWN) {
				windowID = windowModule->getMainWindowID();
			}

			return windowModule->getWindowDroppedFiles(windowID);
		}

		void setWindowFocus(WindowID windowID = NTSHENGN_WINDOW_UNKNOWN) {
			if (!windowModule) {
				return;
			}

			if (windowID == NTSHENGN_WINDOW_UNKNOWN) {
				windowID = windowModule->getMainWindowID();
			}

			windowModule->setWindowFocus(windowID);
		}

		bool isWindowFocused(WindowID windowID = NTSHENGN_WINDOW_UNKNOWN) {
			if (!windowModule) {
				return false;
			}

			if (windowID == NTSHENGN_WINDOW_UNKNOWN) {
				windowID = windowModule->getMainWindowID();
			}

			return windowModule->isWindowFocused(windowID);
		}

		void setWindowTitle(const std::string& title, WindowID windowID = NTSHENGN_WINDOW_UNKNOWN) {
			if (!windowModule) {
				return;
			}

			if (windowID == NTSHENGN_WINDOW_UNKNOWN) {
				windowID = windowModule->getMainWindowID();
			}

			windowModule->setWindowTitle(windowID, title);
		}

		std::string getWindowTitle(WindowID windowID = NTSHENGN_WINDOW_UNKNOWN) {
			if (!windowModule) {
				return "";
			}

			if (windowID == NTSHENGN_WINDOW_UNKNOWN) {
				windowID = windowModule->getMainWindowID();
			}

			return windowModule->getWindowTitle(windowID);
		}

		void setWindowIcon(const Image& image, WindowID windowID = NTSHENGN_WINDOW_UNKNOWN) {
			if (!windowModule) {
				return;
			}

			if (windowID == NTSHENGN_WINDOW_UNKNOWN) {
				windowID = windowModule->getMainWindowID();
			}

			windowModule->setWindowIcon(windowID, image);
		}

		void setClipboardString(const std::string& string) {
			if (!windowModule) {
				return;
			}

			windowModule->setClipboardString(string);
		}

		std::string getClipboardString() {
			if (!windowModule) {
				return "";
			}

			return windowModule->getClipboardString();
		}

		int getMonitorWidth() {
			if (!windowModule) {
				return 0 ;
			}

			return windowModule->getMonitorWidth();
		}

		int getMonitorHeight() {
			if (!windowModule) {
				return 0;
			}

			return windowModule->getMonitorHeight();
		}

		int getMonitorRefreshRate() {
			if (!windowModule) {
				return 0;
			}

			return windowModule->getMonitorRefreshRate();
		}

		float getMonitorDisplayScaling() {
			if (!windowModule) {
				return 0.0f;
			}

			return windowModule->getMonitorDisplayScaling();
		}

		// Graphics
		void setBackgroundColor(const Math::vec4& backgroundColor) {
			if (!graphicsModule) {
				return;
			}

			graphicsModule->setBackgroundColor(backgroundColor);
		}

		void emitParticles(const ParticleEmitter& particleEmitter) {
			if (!graphicsModule) {
				return;
			}

			graphicsModule->emitParticles(particleEmitter);
		}

		void destroyParticles() {
			if (!graphicsModule) {
				return;
			}

			graphicsModule->destroyParticles();
		}

		// Physics
		IntersectionInformation intersect(const ColliderShape& collider1, const ColliderShape& collider2) {
			if (!physicsModule) {
				return IntersectionInformation();
			}

			return physicsModule->intersect(collider1, collider2);
		}
		
		RaycastInformation raycast(const Math::vec3& rayOrigin, const Math::vec3& rayDirection, const ColliderShape& collider, float tMin = 0.0001f, float tMax = 1000000.0f) {
			if (!physicsModule) {
				return RaycastInformation();
			}

			return physicsModule->raycast(rayOrigin, rayDirection, tMin, tMax, collider);
		}

		std::vector<std::pair<Entity, RaycastInformation>> raycastAll(const Math::vec3& rayOrigin, const Math::vec3& rayDirection, float tMin = 0.0001f, float tMax = 1000000.0f) {
			if (!physicsModule) {
				return {};
			}

			return physicsModule->raycastAll(rayOrigin, rayDirection, tMin, tMax);
		}

		void setConstantForces(const Math::vec3& constantForces) {
			if (!physicsModule) {
				return;
			}

			physicsModule->setConstantForces(constantForces);
		}

		Math::vec3 getConstantForces() {
			if (!physicsModule) {
				return Math::vec3(0.0f, 0.0f, 0.0f);
			}

			return physicsModule->getConstantForces();
		}

		std::unordered_map<Entity, PhysicsRenderState> getPhysicsRenderStates() {
			if (!physicsModule) {
				return std::unordered_map<Entity, PhysicsRenderState>();
			}

			return physicsModule->getRenderStates();
		}

		void setPhysicsUpdatesPerSecond(uint32_t physicsUpdatesPerSecond) {
			if (!physicsModule) {
				return;
			}

			physicsModule->setPhysicsUpdatesPerSecond(physicsUpdatesPerSecond);
		}

		uint32_t getPhysicsUpdatesPerSecond() {
			if (!physicsModule) {
				return 0;
			}

			return physicsModule->getPhysicsUpdatesPerSecond();
		}

		// Audio
		SoundSourceID playSound(SoundID soundID, float gain = 1.0f, float pitch = 1.0f, bool looping = false, float startTime = 0.0f) {
			if (!audioModule) {
				return NTSHENGN_SOUND_SOURCE_UNKNOWN;
			}

			return audioModule->playSound(soundID, gain, pitch, looping, startTime);
		}

		SoundSourceID playSoundAtPosition(SoundID soundID, const Math::vec3& position, float gain = 1.0f, float pitch = 1.0f, bool looping = false, float startTime = 0.0f) {
			if (!audioModule) {
				return NTSHENGN_SOUND_SOURCE_UNKNOWN;
			}

			return audioModule->playSoundAtPosition(soundID, position, gain, pitch, looping, startTime);
		}

		void resumeSoundSource(SoundSourceID soundSourceID) {
			if (!audioModule) {
				return;
			}

			audioModule->resumeSoundSource(soundSourceID);
		}

		void pauseSoundSource(SoundSourceID soundSourceID) {
			if (!audioModule) {
				return;
			}

			audioModule->pauseSoundSource(soundSourceID);
		}

		void stopSoundSource(SoundSourceID soundSourceID) {
			if (!audioModule) {
				return;
			}

			audioModule->stopSoundSource(soundSourceID);
		}

		SoundSourceState getSoundSourceState(SoundSourceID soundSourceID) {
			if (!audioModule) {
				return SoundSourceState::Stopped;
			}

			return audioModule->getSoundSourceState(soundSourceID);
		}

		bool isSoundPlaying(SoundID soundID) {
			if (!audioModule) {
				return false;
			}

			return audioModule->isSoundPlaying(soundID);
		}

		void setSoundSourceCurrentTime(SoundSourceID soundSourceID, float newTime) {
			if (!audioModule) {
				return;
			}

			audioModule->setSoundSourceCurrentTime(soundSourceID, newTime);
		}
		
		float getSoundSourceCurrentTime(SoundSourceID soundSourceID) {
			if (!audioModule) {
				return false;
			}

			return audioModule->getSoundSourceCurrentTime(soundSourceID);
		}


		void setSoundSourcePosition(SoundSourceID soundSourceID, const Math::vec3& newPosition) {
			if (!audioModule) {
				return;
			}

			audioModule->setSoundSourcePosition(soundSourceID, newPosition);
		}

		Math::vec3 getSoundSourcePosition(SoundSourceID soundSourceID) {
			if (!audioModule) {
				return Math::vec3(0.0f, 0.0f, 0.0f);
			}

			return audioModule->getSoundSourcePosition(soundSourceID);
		}

		void setSoundSourceGain(SoundSourceID soundSourceID, float newGain) {
			if (!audioModule) {
				return;
			}

			audioModule->setSoundSourceGain(soundSourceID, newGain);
		}

		float getSoundSourceGain(SoundSourceID soundSourceID) {
			if (!audioModule) {
				return 0.0f;
			}

			return audioModule->getSoundSourceGain(soundSourceID);
		}

		void setSoundSourcePitch(SoundSourceID soundSourceID, float newPitch) {
			if (!audioModule) {
				return;
			}

			audioModule->setSoundSourcePitch(soundSourceID, newPitch);
		}

		float getSoundSourcePitch(SoundSourceID soundSourceID) {
			if (!audioModule) {
				return 0.0f;
			}

			return audioModule->getSoundSourcePitch(soundSourceID);
		}

		void setSoundSourceLooping(SoundSourceID soundSourceID, bool looping) {
			if (!audioModule) {
				return;
			}

			audioModule->setSoundSourceLooping(soundSourceID, looping);
		}

		bool isSoundSourceLooping(SoundSourceID soundSourceID) {
			if (!audioModule) {
				return false;
			}

			return audioModule->isSoundSourceLooping(soundSourceID);
		}

		void setMasterGain(float newGain) {
			if (!audioModule) {
				return;
			}

			audioModule->setMasterGain(newGain);
		}

		float getMasterGain() {
			if (!audioModule) {
				return 0.0f;
			}

			return audioModule->getMasterGain();
		}

		void startAudioInputCapture() {
			if (!audioModule) {
				return;
			}

			audioModule->startAudioInputCapture();
		}

		SoundID stopAudioInputCapture() {
			if (!audioModule) {
				return NTSHENGN_SOUND_UNKNOWN;
			}

			return audioModule->stopAudioInputCapture();
		}

		// Animation
		void playAnimation(Entity entity, Animation* animation, bool looping = false) {
			if (!graphicsModule) {
				return;
			}

			graphicsModule->playAnimation(entity, animation, looping);
		}

		void resumeAnimation(Entity entity) {
			if (!graphicsModule) {
				return;
			}

			graphicsModule->resumeAnimation(entity);
		}

		void pauseAnimation(Entity entity) {
			if (!graphicsModule) {
				return;
			}

			graphicsModule->pauseAnimation(entity);
		}

		void stopAnimation(Entity entity) {
			if (!graphicsModule) {
				return;
			}

			graphicsModule->stopAnimation(entity);
		}

		Animation* getPlayingAnimation(Entity entity) {
			if (!graphicsModule) {
				return nullptr;
			}

			return graphicsModule->getPlayingAnimation(entity);
		}

		bool isAnimationPlaying(Entity entity, Animation* animation) {
			if (!graphicsModule) {
				return false;
			}

			return graphicsModule->isAnimationPlaying(entity, animation);
		}

		void setAnimationCurrentTime(Entity entity, float newTime) {
			if (!graphicsModule) {
				return;
			}

			graphicsModule->setAnimationCurrentTime(entity, newTime);
		}

		float getAnimationCurrentTime(Entity entity) {
			if (!graphicsModule) {
				return 0.0f;
			}

			return graphicsModule->getAnimationCurrentTime(entity);
		}

		void setAnimationSpeed(Entity entity, float newSpeed) {
			if (!graphicsModule) {
				return;
			}

			graphicsModule->setAnimationSpeed(entity, newSpeed);
		}

		float getAnimationSpeed(Entity entity) {
			if (!graphicsModule) {
				return false;
			}

			return graphicsModule->getAnimationSpeed(entity);
		}

		// UI
		void drawUIText(FontID fontID, const std::wstring& text, AnchorPoint anchorPoint, CoordinateType coordinateType, const Math::vec2& position, float rotation = 0.0f, const Math::vec2& scale = Math::vec2(1.0f, 1.0f), const Math::vec4& color = Math::vec4(0.0f, 0.0f, 0.0f, 1.0f)) {
			if (!graphicsModule) {
				return;
			}

			graphicsModule->drawUIText(fontID, text, anchorPoint, coordinateType, position, rotation, scale, color);
		}

		void drawUIText(FontID fontID, const std::string& text, AnchorPoint anchorPoint, CoordinateType coordinateType, const Math::vec2& position, float rotation = 0.0f, const Math::vec2& scale = Math::vec2(1.0f, 1.0f), const Math::vec4& color = Math::vec4(0.0f, 0.0f, 0.0f, 1.0f)) {
			if (!graphicsModule) {
				return;
			}

			std::wstring wideString(text.begin(), text.end());

			graphicsModule->drawUIText(fontID, wideString, anchorPoint, coordinateType, position, rotation, scale, color);
		}

		void drawUILine(CoordinateType coordinateType, const Math::vec2& start, const Math::vec2& end, const Math::vec4& color = Math::vec4(1.0f, 1.0f, 1.0f, 1.0f)) {
			if (!graphicsModule) {
				return;
			}

			graphicsModule->drawUILine(coordinateType, start, end, color);
		}

		void drawUIRectangle(CoordinateType coordinateType, const Math::vec2& position, const Math::vec2& size, const Math::vec4& color = Math::vec4(1.0f, 1.0f, 1.0f, 1.0f)) {
			if (!graphicsModule) {
				return;
			}

			graphicsModule->drawUIRectangle(coordinateType, position, size, color);
		}

		void drawUIImage(ImageID imageID, ImageSamplerFilter imageSamplerFilter, AnchorPoint anchorPoint, CoordinateType coordinateType, const Math::vec2& position, float rotation = 0.0f, const Math::vec2& scale = Math::vec2(1.0f, 1.0f), const Math::vec4& color = Math::vec4(1.0f, 1.0f, 1.0f, 1.0f)) {
			if (!graphicsModule) {
				return;
			}

			graphicsModule->drawUIImage(imageID, imageSamplerFilter, anchorPoint, coordinateType, position, rotation, scale, color);
		}

		// Platform
		PlatformUserInfo getPlatformUserInfo() {
			if (!platformModule) {
				return PlatformUserInfo();
			}

			return platformModule->getUserInfo();
		}

		std::vector<PlatformUserInfo> getPlatformUserFriendsInfo() {
			if (!platformModule) {
				return {};
			}

			return platformModule->getUserFriendsInfo();
		}

		void unlockPlatformAchievement(const std::string& achievementID) {
			if (!platformModule) {
				return;
			}

			platformModule->unlockAchievement(achievementID);
		}

		void lockPlatformAchievement(const std::string& achievementID) {
			if (!platformModule) {
				return;
			}

			platformModule->lockAchievement(achievementID);
		}

		bool isPlatformAchievementUnlocked(const std::string& achievementID) {
			if (!platformModule) {
				return false;
			}

			return platformModule->isAchievementUnlocked(achievementID);
		}

		void showPlatformOverlay() {
			if (!platformModule) {
				return;
			}

			platformModule->showOverlay();
		}

		bool isPlatformOverlayVisible() {
			if (!platformModule) {
				return false;
			}

			return platformModule->isOverlayVisible();
		}

		// Frame Manager
		void setMaxFPS(uint32_t maxFPS) {
			frameManager->setMaxFPS(maxFPS);
		}

		uint32_t getMaxFPS() {
			return frameManager->getMaxFPS();
		}

		uint32_t getFPS() {
			return frameManager->getFPS();
		}

		// Multithreading
		void executeJob(const std::function<void()>& job) {
			jobSystem->execute(job);
		}

		void dispatchJob(uint32_t jobCount, uint32_t jobsPerWorker, const std::function<void(JobDispatchArguments)>& job) {
			jobSystem->dispatch(jobCount, jobsPerWorker, job);
		}

		void waitAllThreads() {
			jobSystem->wait();
		}

		uint32_t getNumThreads() {
			return jobSystem->getNumThreads();
		}

		// Networking
		ServerSocketInterface* createServerSocket(uint16_t port, NetworkType networkType = NetworkType::UDP) {
			return networking->createServerSocket(port, networkType);
		}

		ClientSocketInterface* createClientSocket(NetworkType networkType = NetworkType::UDP) {
			return networking->createClientSocket(networkType);
		}

		void closeServerSocket(ServerSocketInterface* serverSocket) {
			networking->closeServerSocket(serverSocket);
		}

		void closeClientSocket(ClientSocketInterface* clientSocket) {
			networking->closeClientSocket(clientSocket);
		}

		// Scripting
		template <typename T>
		T* createScript() {
			return scriptManager->createScript<T>();
		}

		// Profiling
		void startProfiling(const std::string& profilingSessionName) {
			profiler->start(profilingSessionName);
		}

		ProfilerResultNode getProfilingResults() {
			return profiler->getResults();
		}

		ProfilerResultNode endProfiling() {
			return profiler->end();
		}

		bool isProfilerRunning() {
			return profiler->isRunning();
		}

		void startProfilingBlock(const std::string& profilingBlockName) {
			profiler->startBlock(profilingBlockName);
		}

		void endProfilingBlock() {
			profiler->endBlock();
		}
	
	public:
		void setEntityID(Entity passEntityID) { entityID = passEntityID; }
		void setModules(GraphicsModuleInterface* passGraphicsModule, PhysicsModuleInterface* passPhysicsModule, WindowModuleInterface* passWindowModule, AudioModuleInterface* passAudioModule, PlatformModuleInterface* passPlatformModule) {
			graphicsModule = passGraphicsModule;
			physicsModule = passPhysicsModule;
			windowModule = passWindowModule;
			audioModule = passAudioModule;
			platformModule = passPlatformModule;
		}
		void setScriptManager(ScriptManagerInterface* passScriptManager) { scriptManager = passScriptManager; }
		void setCommandLine(CommandLineInterface* passCommandLine) { commandLine = passCommandLine; }
		void setECS(ECSInterface* passECS) { ecs = passECS; }
		void setAssetManager(AssetManagerInterface* passAssetManager) { assetManager = passAssetManager; }
		void setFrameManager(FrameManagerInterface* passFrameManager) { frameManager = passFrameManager; }
		void setJobSystem(JobSystemInterface* passJobSystem) { jobSystem = passJobSystem; }
		void setProfiler(ProfilerInterface* passProfiler) { profiler = passProfiler; }
		void setNetworking(NetworkingInterface* passNetworking) { networking = passNetworking; }
		void setSceneManager(SceneManagerInterface* passSceneManager) { sceneManager = passSceneManager; }

	protected:
		Entity entityID = NTSHENGN_ENTITY_UNKNOWN;

		GraphicsModuleInterface* graphicsModule = nullptr;
		PhysicsModuleInterface* physicsModule = nullptr;
		WindowModuleInterface* windowModule = nullptr;
		AudioModuleInterface* audioModule = nullptr;
		PlatformModuleInterface* platformModule = nullptr;

		ScriptManagerInterface* scriptManager = nullptr;

		CommandLineInterface* commandLine = nullptr;

		ECSInterface* ecs = nullptr;

		AssetManagerInterface* assetManager = nullptr;

		FrameManagerInterface* frameManager = nullptr;

		JobSystemInterface* jobSystem = nullptr;

		ProfilerInterface* profiler = nullptr;

		NetworkingInterface* networking = nullptr;

		SceneManagerInterface* sceneManager = nullptr;
	};

}