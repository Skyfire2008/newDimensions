#pragma once

/**
 * @brief Sets up Jolt: memory allocator, type registry, and log and assert output.
 *
 * Call once at startup, before creating any Jolt object.
 */
void initPhysics();

/**
 * @brief Releases what initPhysics() set up. Call once at shutdown.
 */
void shutdownPhysics();
