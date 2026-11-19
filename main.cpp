#include <iostream>
#include <cstdlib>
#include "bowling_frame.h"
#include <random>

using namespace std;

std::random_device dev_main;
std::mt19937 rng_main(dev_main());

const int NUM_FRAMES = 10;
// Max rolls in a game: 2 per frame for frames 1-9, plus up to 3 in frame 10
const int MAX_ROLLS = 21;

int current_game_total(Bowling_Frame * first_frame)
{
	Bowling_Frame * temp = first_frame;
	int game_total = 0;
	int temp_total = 0;
	while(temp)
	{
		game_total += temp->frame_score();
		temp = temp->next_frame();
	}
	return game_total;
}

int main(int argc, char * argv[])
{
	//require exactly 1 command-line argument: number of players
	if (argc < 2)
	{
		cout << "Error: need a command line argument for the number of players" << endl;
		return 1;
	}

	int num_players = atoi(argv[1]);
	if (num_players < 1)
	{
		cout << "Error: number of players must be a positive integer." << endl;
		cout << "Usage: " << argv[0] << " <num_players>" << endl;
		return 1;
	}

	cout << "Player count is: " << num_players << endl;

	//array of Bowling_Frame pointers, one per player (holds each player's 1st frame)
	Bowling_Frame ** players = new Bowling_Frame*[num_players];

	//create 10 frames per player on the heap and link them (doubly linked list)
	for (int p = 0; p < num_players; p++)
	{
		players[p] = new Bowling_Frame(1);
		Bowling_Frame * prev = players[p];

		for (int f = 2; f <= NUM_FRAMES; f++)
		{
			Bowling_Frame * frame = new Bowling_Frame(f);
			prev->next_frame(frame);
			frame->prev_frame(prev);
			prev = frame;
		}
	}

	//roll the game: each call fills the next open roll in the player's list.
	//21 calls covers the longest possible game; extra calls do nothing.
	for (int p = 0; p < num_players; p++)
	{
		for (int r = 0; r < MAX_ROLLS; r++)
		{
			players[p]->update_scores();
		}
	}

	//print every frame and the total game score for each player
	for (int p = 0; p < num_players; p++)
	{
		Bowling_Frame * traverse = players[p];

		while (traverse)
		{
			cout << "Frame " << traverse->frame_num() << ": " << endl
				 << " Score 1: " << traverse->score1() << endl
				 << " Score 2: " << traverse->score2() << endl;

			//10th frame can have a 3rd roll after a strike or spare
			if (traverse->frame_num() == NUM_FRAMES && (traverse->strike() || traverse->spare()))
				cout << " Score 3: " << traverse->score3() << endl;

			cout << " Frame Score: " << traverse->frame_score() << endl;

			traverse = traverse->next_frame();
		}

		cout << endl << "Total Game Score for player " << p + 1 << ": "
			 << current_game_total(players[p]) << endl << endl;
	}

	//clean up: Bowling_Frame destructor deletes the rest of the list
	for (int p = 0; p < num_players; p++)
	{
		delete players[p];
	}
	delete [] players;

	return 0;
}