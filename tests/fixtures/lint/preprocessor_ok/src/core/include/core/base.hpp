#pragma once
#define PICKYGIT_ASSERT(cond) ((cond) ? void() : ::pickygit::fail(#cond))
