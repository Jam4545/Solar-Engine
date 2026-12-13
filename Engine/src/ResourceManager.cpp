#include "ResourceManager.h"
#include <SDL3_image/SDL_image.h>
#include <iostream>

namespace Solar {
	ResourceManager::~ResourceManager() {
		UnloadAll();
	}

	void ResourceManager::LoadTexture(std::string name, std::string texFilePath)
	{
		// Check if texture already exists
		if (textures.contains(name)) {
			std::cout << "Error: texture already exists with name: " << name << std::endl;
			return;
		}

		// Load texture
		SDL_Texture* texture = IMG_LoadTexture(&renderer, texFilePath.c_str());
		if (texture) {
			textures.insert(std::pair<std::string, std::shared_ptr<SDL_Texture>>( name, texture));
		}
		else {
			std::cout << "Error: could not open file with path: " << texFilePath << std::endl;
		}
	}

	void ResourceManager::UnloadTexture(std::string name)
	{
		if (textures.contains(name)) {
			SDL_DestroyTexture(textures[name].get());
			textures[name].reset();
			textures.erase(name);
		}
	}

	void ResourceManager::UnloadAll() {
		for (auto& x : textures) {
			
		}
	}

	std::shared_ptr<SDL_Texture>  ResourceManager::GetTexture(std::string name) {
		if (textures.contains(name)) {
			return textures[name];
		}
		
		std::cout << "Error: could not find texture with name: " << name << std::endl;
	}
}
