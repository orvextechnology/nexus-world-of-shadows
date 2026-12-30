#include "NexusGameMode.h"
#include "NexusCharacter.h"

ANexusGameMode::ANexusGameMode()
{
    DefaultPawnClass = ANexusCharacter::StaticClass();
}
