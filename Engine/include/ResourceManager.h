#pragma once
#include <map>
#include <string>
#include <memory>
#include <SDL3/SDL.h>

#define ErrorTexFilePath  "Resources/errorTexture.png"

namespace Solar {
	class ResourceManager {
	public:
		ResourceManager(SDL_Renderer& _renderer);;
		~ResourceManager();

		void LoadTexture(std::string name, std::string texFilePath);
		void UnloadTexture(std::string name);
		void UnloadAll();
		SDL_Texture& GetTexture(std::string name);

	private:
		SDL_Renderer& renderer;

		struct SDLTextureDeleter {
			void operator()(SDL_Texture* tex) { SDL_DestroyTexture(tex); };
		};

		std::map<std::string, std::unique_ptr<SDL_Texture, SDLTextureDeleter>> textures;
		std::unique_ptr<SDL_Texture, SDLTextureDeleter> errorTexture;
	};
}