#include "StarVK/svk.hpp"

std::unique_ptr<StarVK::Context> context;

int main() {

	StarVK::ContextDesc contDesc{};
	contDesc.EnableVSync = false;
	contDesc.WinWidth = 800;
	contDesc.WinHeight = 600;
	contDesc.WinTitle = "StarVK";
	context = std::make_unique<StarVK::Context>(contDesc);

	while (!glfwWindowShouldClose(context->window())) {
		glfwPollEvents();

		if (glfwGetKey(context->window(), GLFW_KEY_ESCAPE) == GLFW_PRESS) {
			break;
		}
	}

	return 0;
}