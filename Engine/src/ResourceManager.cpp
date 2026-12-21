#include "ResourceManager.h"
#include <SDL3_image/SDL_image.h>
#include <iostream>

namespace Solar {
	ResourceManager::ResourceManager(SDL_Renderer& _renderer) : renderer(_renderer)
	{
		std::cout << "Initialising Resource Manager... ";

		SDL_Texture* texture = IMG_LoadTexture(&renderer, std::string(ErrorTexFilePath).c_str());
		if (texture) {
			errorTexture = std::unique_ptr<SDL_Texture, SDLTextureDeleter>(texture);
		}
		else {
			std::cout << "No file with name: errorTexture.png was found, include any texture with this name in the resources folder to help with debugging.\n" << std::endl;
		}

		std::cout << "Done\n";
	}

	ResourceManager::~ResourceManager() {
		UnloadAll();
	}

	void ResourceManager::LoadTexture(std::string name, std::string texFilePath)
	{
		// Check if texture is valid
		if (textures.contains(name)) {
			std::cout << "Error: texture already exists with name: " << name << std::endl;
			return;
		}

		// Load texture
		SDL_Texture* texture = IMG_LoadTexture(&renderer, texFilePath.c_str());
		if (texture) {
			textures[name] = std::unique_ptr<SDL_Texture, SDLTextureDeleter>(texture);
		}
		else {
			std::cout << "Error: could not open file with path: " << texFilePath << std::endl;
			std::cout << SDL_GetError() << std::endl;
		}
	}

	void ResourceManager::UnloadTexture(std::string name)
	{
		if (textures.contains(name)) {
			//SDL_DestroyTexture(textures[name].get());
			textures[name].reset();
			textures.erase(name);
		}
	}

	void ResourceManager::UnloadAll() {
		// Delete all textures
		for (auto& x : textures) x.second.reset();

		textures.clear();
	}

	SDL_Texture&  ResourceManager::GetTexture(std::string name) {
		if (textures.contains(name)) {
			return *textures[name].get();
		}
		
		std::cout << "Error: could not find texture with name: " << name << std::endl;
		return *errorTexture;
	}
}
