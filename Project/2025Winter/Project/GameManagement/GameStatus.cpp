#include "GameStatus.h"

GameStatus::Statement& GameStatus::GetGameState()
{
	static Statement state;
	return state;
}
