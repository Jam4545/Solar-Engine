#include "ResourceManager.h"
#include <SDL3_image/SDL_image.h>
#include <iostream>

namespace Solar {
	void ResourceManager::CreateTexture(std::string name, std::string texFilePath)
	{
		SDL_Texture* texture = IMG_LoadTexture(&renderer, texFilePath.c_str());
		if (texture) {
			textures.insert(std::pair<std::string, std::shared_ptr<SDL_Texture>>( name, texture));
		}
		else {
			std::cout << "Error: could not open file with path: " << texFilePath << std::endl;
		}
	}


	std::shared_ptr<SDL_Texture>  ResourceManager::GetTexture(std::string name) {
		if (textures.contains(name)) {
			return textures[name];
		}
		
		std::cout << "Error: could not find texture with name: " << name << std::endl;
	}
}
