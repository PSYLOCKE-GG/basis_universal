// File: basisu_wasm_alloc_guard.h - Turns a failed allocation in an API call into a failed result.
#pragma once
#include <new>
#include "../transcoder/basisu_containers.h"

namespace basisu
{
	// True when the last guarded API call on this thread failed to allocate.
	inline bool& wasm_alloc_failure()
	{
		return container_alloc_failure();
	}

	// Runs f. A container allocation that fails in f sets wasm_alloc_failure(). With C++ exceptions,
	// a std::bad_alloc gives failed.
	template<typename R, typename F>
	R wasm_guard_alloc(R failed, F&& f)
	{
		wasm_alloc_failure() = false;
#if defined(__cpp_exceptions) || defined(_CPPUNWIND)
		try
		{
			return f();
		}
		catch (const std::bad_alloc&)
		{
			wasm_alloc_failure() = true;
			return failed;
		}
#else
		BASISU_NOTE_UNUSED(failed);
		return f();
#endif
	}
}
