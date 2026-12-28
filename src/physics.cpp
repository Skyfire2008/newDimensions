#include "physics.h"

#include <Jolt/Jolt.h>

#include <Jolt/Core/Factory.h>
#include <Jolt/Core/IssueReporting.h>
#include <Jolt/RegisterTypes.h>

#include <SDL3/SDL_log.h>

#include <cstdarg>

namespace {

/**
 * @brief Sends Jolt's log messages to SDL's log.
 * @param format printf-style format string
 */
void traceToLog(const char* format, ...) {
	va_list args;
	va_start(args, format);
	SDL_LogMessageV(SDL_LOG_CATEGORY_APPLICATION, SDL_LOG_PRIORITY_INFO, format, args);
	va_end(args);
}

#ifdef JPH_ENABLE_ASSERTS
/**
 * @brief Reports a failed Jolt assert (Debug builds only).
 * @param expression the expression that was false
 * @param message optional extra message, may be null
 * @param file source file of the assert
 * @param line line of the assert
 * @return true to stop in the debugger
 */
bool assertToLog(const char* expression, const char* message, const char* file, JPH::uint line) {
	SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Jolt assert failed: %s:%u: (%s) %s", file, line, expression,
	             message != nullptr ? message : "");
	return true;
}
#endif

} // namespace

void initPhysics() {
	JPH::RegisterDefaultAllocator();
	JPH::Trace = traceToLog;
	JPH_IF_ENABLE_ASSERTS(JPH::AssertFailed = assertToLog;)

	JPH::Factory::sInstance = new JPH::Factory();
	JPH::RegisterTypes();
}

void shutdownPhysics() {
	JPH::UnregisterTypes();
	delete JPH::Factory::sInstance;
	JPH::Factory::sInstance = nullptr;
}
