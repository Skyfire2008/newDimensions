#pragma once

/**
 * @brief Prints OpenGL errors and warnings to the log as they happen.
 *
 * Needs a current OpenGL 4.3+ context created with the debug flag. Does nothing
 * if the driver doesn't provide debug output.
 */
void enableGlDebugOutput();
