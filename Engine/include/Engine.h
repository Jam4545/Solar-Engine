#pragma once
#include <memory>

namespace Solar {
	class BaseApplication {
	public:

	private:
		
	};

	class Engine {
	public:
		Engine();
		~Engine();
		
		void Init();
		int Run(BaseApplication& application);

	private:
		struct Impl;
		std::unique_ptr<Impl> impl;
	};
}