#include "tolower_data.h"

#include <base/str.h>
namespace ddnet_base
{

	int str_utf8_tolower_codepoint(int code)
	{
		auto it = UPPER_TO_LOWER_CODEPOINT_MAP.find(code);
		return it == UPPER_TO_LOWER_CODEPOINT_MAP.end() ? code : it->second;
	}
} // end namespace
