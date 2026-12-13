#pragma once
#include <map>
#include <string>
#include <memory>
#include <SDL3/SDL.h>

namespace Solar {
	class ResourceManager {
	public:
		ResourceManager(SDL_Renderer& _renderer) : renderer(_renderer) {};
		~ResourceManager();

		void LoadTexture(std::string name, std::string texFilePath);
		void UnloadTexture(std::string name);
		void UnloadAll();
		std::shared_ptr<SDL_Texture> GetTexture(std::string name);

	private:
		SDL_Renderer& renderer;
		std::map<std::string, std::shared_ptr<SDL_Texture>> textures;
	};
}