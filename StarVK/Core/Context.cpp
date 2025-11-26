#include "Context.hpp"

StarVK::Context::Context(ContextDesc& desc) {
    Create(desc);
}

void StarVK::Context::Clear() {
    if (m_window) {
        glfwDestroyWindow(m_window);
    }
    glfwTerminate();
}

StarVK::Context::~Context() {
    Clear();
}

StarVK::Context::Context(Context&& other) noexcept
    : m_desc(std::move(other.m_desc)),
    m_window(other.m_window),
    m_context(std::move(other.m_context)),
    m_instance(std::move(other.m_instance))
{
    other.m_window = nullptr;
}

StarVK::Context& StarVK::Context::operator=(Context&& other) noexcept {
    if (this != &other) {
        Clear();

        m_desc = std::move(other.m_desc);
        m_window = other.m_window;
        m_context = std::move(other.m_context);
        m_instance = std::move(other.m_instance);

        other.m_window = nullptr;
    }
    return *this;
}

StarVK::Result StarVK::Context::Create(ContextDesc& desc) {
    m_desc = std::move(desc);

    Result res{ 0, "Context create", ErrorLevel::SUCCESS };

    if (const sU16 glfwRes = initGLFW(); glfwRes != 0) {
        return Result{ glfwRes, "Failed to initialize glfw", ErrorLevel::FATAL };
    }

    if (const sU16 instanceRes = createInstance(); instanceRes != 0) {
        return Result{ instanceRes, "Failed to create instance", ErrorLevel::FATAL };
    }

    return res;
}

sU16 StarVK::Context::initGLFW() {
    if (!glfwInit()) {
        STARVK_LOG(ErrorLevel::FATAL, "Failed to initialize GLFW", 1);
        return 1;
    }

    glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
    glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);

    STARVK_ASSERT(glfwVulkanSupported(), "Vulkan not supported", 2);

    m_window = glfwCreateWindow(m_desc.WinWidth, m_desc.WinHeight,
                                m_desc.WinTitle.c_str(), nullptr, nullptr);

    STARVK_ASSERT(m_window, "Failed to create window", 3);

    Debug::LOG(ErrorLevel::SUCCESS, "Context was created successfully", 0);

    return 0;
}

sU16 StarVK::Context::createInstance() {
    vk::ApplicationInfo appInfo;
    appInfo.pApplicationName = m_desc.WinTitle.c_str();
    appInfo.applicationVersion = VK_MAKE_VERSION(1, 0, 0);
    appInfo.pEngineName = "StarLine Engine";
    appInfo.engineVersion = VK_MAKE_VERSION(1, 0, 0);
    appInfo.apiVersion = VK_API_VERSION_1_4;

    sU32 extCount = 0;
    const char** requiredExts = glfwGetRequiredInstanceExtensions(&extCount);

    STARVK_ASSERT(requiredExts && extCount > 0, "No required extensions", 4);

#ifdef STARVK_DEBUG
    const auto availableExtensions = vk::enumerateInstanceExtensionProperties();
    std::vector<const char*> enabledExtensions(requiredExts, requiredExts + extCount);

    for (const char* ext : enabledExtensions) {
        const bool found = std::any_of(availableExtensions.begin(), availableExtensions.end(),
            [ext](const vk::ExtensionProperties& prop) {
                return std::strcmp(prop.extensionName, ext) == 0;
            });

        STARVK_ASSERT(found, "Extension not available", 5);
    }
#endif

    vk::InstanceCreateInfo createInfo;
    createInfo.pApplicationInfo = &appInfo;
    createInfo.enabledExtensionCount = extCount;
    createInfo.ppEnabledExtensionNames = requiredExts;

    STARVK_TRY_VK(
        m_instance = vk::raii::Instance(m_context, createInfo),
        6
    );

    return 0;
}