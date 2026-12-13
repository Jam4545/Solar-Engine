#pragma once
#include "Component.h"

namespace Solar {

	// Attach a child of this component it to an object to define it's render layer
	struct BaseRenderLayerComponent : public Component {
		bool renderLayer = true;
	};

}