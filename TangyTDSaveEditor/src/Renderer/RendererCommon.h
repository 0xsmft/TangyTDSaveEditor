#pragma once

#define DX_FREE_RESOURCE( x ) if( x ) x->Release(); x = nullptr