#pragma once
#include <map>
#include <string>
#include <memory>
#include <SDL3/SDL.h>

namespace Solar {
	class ResourceManager {
	public:
		ResourceManager(SDL_Renderer& _renderer) : renderer(_renderer) {};
		void CreateTexture(std::string name, std::string texFilePath);
		std::shared_ptr<SDL_Texture> GetTexture(std::string name);

	private:
		SDL_Renderer& renderer;
		std::map<std::string, std::shared_ptr<SDL_Texture>> textures;
	};
}