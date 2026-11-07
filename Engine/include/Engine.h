#pragma once
#include <memory>

namespace Solar {
	class BaseApplication {
	public:
		virtual void Begin() = 0;
		virtual void Update() = 0;
		virtual void Render() = 0;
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