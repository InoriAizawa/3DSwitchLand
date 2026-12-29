#include "Library/Sead/PrimitiveRendererDisposer.hpp"

#include "Library/Sead/PrimitiveRenderer.hpp"
#include "System/Application.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

sead::PrimitiveRendererDisposer::~PrimitiveRendererDisposer()
{
    if (this == sPrimitiveRendererDisposer) {
        sPrimitiveRendererDisposer = NULL;
        sead::PrimitiveRenderer* sPrimitiveRenderer2 = sPrimitiveRenderer;
        (((sead::IDisposer*)sPrimitiveRenderer2))->~IDisposer();
        sPrimitiveRenderer = NULL;
    }
}
