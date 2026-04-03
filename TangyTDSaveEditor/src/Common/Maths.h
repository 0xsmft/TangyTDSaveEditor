#pragma once

struct FVec2
{
	float X = 0.0F, Y = 0.0F;
};

struct FVec3
{
	FVec3() = default;

	float X = 0.0F, Y = 0.0F, Z = 0.0F;
};

inline float* ValuePtrFVec3( FVec3& rVec )
{
	return &( rVec.X );
}

inline float* ValuePtrFVec2( FVec2& rVec )
{
	return &( rVec.X );
}
