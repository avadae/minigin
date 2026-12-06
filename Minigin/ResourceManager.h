#ifndef MINIGIN_RESOURCEMANAGER_H
#define MINIGIN_RESOURCEMANAGER_H
#include <filesystem>
#include <string>
#include <memory>
#include <map>
#include "Singleton.h"

namespace dae
{
	class Texture2D;
	class Font;
	class ResourceManager final : public Singleton<ResourceManager>
	{
	public:
		void Init(const std::filesystem::path& data);
		void UnloadUnusedResources();
		void Destroy();
		[[nodiscard]] std::shared_ptr<Texture2D> LoadTexture(const std::string& file);
		[[nodiscard]] std::shared_ptr<Font> LoadFont(const std::string& file, uint8_t size);
		[[nodiscard]] static std::filesystem::path ToFullPath(const std::filesystem::path& file);
	private:
		std::filesystem::path m_dataPath;
		std::map<std::string, std::shared_ptr<Texture2D>> m_loadedTextures;
		std::map<std::pair<std::string, uint8_t>, std::shared_ptr<Font>> m_loadedFonts;

		friend class Singleton<ResourceManager>;
		ResourceManager() = default;
	};
}
#endif // MINIGIN_RESOURCEMANAGER_H
