#ifndef MINIGIN_SCENEMANAGER_H
#define MINIGIN_SCENEMANAGER_H
#include <vector>
#include <memory>
#include "Scene.h"
#include "Singleton.h"

namespace dae
{
	class Scene;
	class SceneManager final : public Singleton<SceneManager>
	{
	public:
		Scene& CreateScene();
		void Update();
		void Render();
		void Shutdown();
	private:
		friend class Singleton<SceneManager>;
		SceneManager() = default;
		virtual ~SceneManager() = default;
		std::vector<std::unique_ptr<Scene>> m_scenes{};
	};
}
#endif // MINIGIN_SCENEMANAGER_H
