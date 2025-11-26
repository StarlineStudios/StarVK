#ifndef CONTEXT_HPP
#define CONTEXT_HPP

#include "../Tools.hpp"
#define GLFW_INCLUDE_VULKAN
#include <GLFW/glfw3.h>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_raii.hpp>

namespace StarVK {

    struct ContextDesc {
        sU16 WinWidth;
        sU16 WinHeight;
        sString WinTitle;
        bool EnableVSync;
    };

    class Context {

    public:
        Context() {}
        Context(ContextDesc& desc);
        ~Context();

        Context(Context&& other) noexcept;
        Context& operator=(Context&& other) noexcept;
        Context(const Context&) = delete;
        Context& operator=(const Context&) = delete;

        Result Create(ContextDesc& desc);
        void Clear();

        GLFWwindow* window() const { return m_window; }
        const vk::raii::Instance& instance() const { return m_instance; }
        const vk::raii::Context& context() const { return m_context; }

    private:
        ContextDesc m_desc;

        sU16 initGLFW();
        sU16 createInstance();

        GLFWwindow* m_window;
        vk::raii::Context m_context;
        vk::raii::Instance m_instance{ nullptr };

    };

}
#endif