#pragma once
#include <map>
#include <string>
#include <SDL3/SDL.h>

namespace Solar {
	class ResourceManager {
	public:
		ResourceManager(SDL_Renderer& _renderer) : renderer(_renderer) {};
		void CreateTexture(std::string name, std::string texFilePath);
		SDL_Texture* GetTexture(std::string name);

	private:
		SDL_Renderer& renderer;
		std::map<std::string, SDL_Texture> textures;
	};
}