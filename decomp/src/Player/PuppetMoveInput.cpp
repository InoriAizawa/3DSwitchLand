#include "Player/PuppetMoveInput.hpp"

#include "Math/Vector.hpp"
#include "Player/PlayerBindPuppet.hpp"
#include "Player/PlayerInput.hpp"

sead::Vector3f& rp::getPuppetMoveInput(PlayerBindPuppet* puppet)
{
    PlayerInput* input = puppet->getInput();
    return input->getMoveInput();
}
