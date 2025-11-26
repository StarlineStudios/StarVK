#ifndef TOOLS_HPP
#define TOOLS_HPP

#include <iostream>
#include <string>
#include <set>
#include <vector>
#include <array>
#include <unordered_map>
#include <algorithm>
#include <ranges>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_raii.hpp>

using sU32 = uint32_t;
using sU16 = uint16_t;
using s8 = uint8_t;
using sString = std::string;

namespace StarVK {

	enum class ErrorLevel {
		ERROR = 1,
		FATAL = 2,
		INFO = 3,
		SUCCESS = 4,
		DEBUG = 5,
		VKERROR = 6
	};

	struct Result {
		sU32 code;
		sString message;
		ErrorLevel level;
	};

	class Debug {
	public:

		static void LOG(ErrorLevel level, std::string message, sU32 code);
		static void ClearConsole();
	};
}

#ifdef STARVK_DEBUG
#define STARVK_ASSERT(condition, message, code) \
        do { \
            if (!(condition)) { \
                Debug::LOG(ErrorLevel::FATAL, (message), (code)); \
                return (code); \
            } \
        } while(0)

#define STARVK_LOG(level, message, code) Debug::LOG((level), (message), (code))

#define STARVK_TRY_VK(operation, error_code) \
        try { \
            operation; \
        } catch (const vk::SystemError& e) { \
            Debug::LOG(ErrorLevel::VKERROR, e.what(), e.code().value()); \
            return (error_code); \
        } catch (const std::exception& err) { \
            Debug::LOG(ErrorLevel::VKERROR, err.what(), 10009); \
            return (error_code); \
        }

#else
#define STARVK_ASSERT(condition, message, code) \
        do { \
            if (!(condition)) { \
                return (code); \
            } \
        } while(0)

#define STARVK_LOG(level, message, code) ((void)0)

#define STARVK_TRY_VK(operation, error_code) \
        try { \
            operation; \
        } catch (...) { \
            return (error_code); \
        }
#endif

#endif