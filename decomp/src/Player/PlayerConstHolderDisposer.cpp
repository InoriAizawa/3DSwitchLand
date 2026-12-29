#include "Player/PlayerConstHolderDisposer.hpp"

#include "Player/PlayerParts.hpp"
#include "Types.hpp"

PlayerConstHolderDisposer::~PlayerConstHolderDisposer()
{
    if (this == sPlayerConstHolderDisposer) {
        sPlayerConstHolderDisposer = NULL;
        sPlayerConstHolder = NULL;
    }
}
