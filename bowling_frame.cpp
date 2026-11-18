#include "bowling_frame.h"
#include <random>
#include <cstddef>

std::random_device dev;
std::mt19937 rng(dev());

Bowling_Frame::Bowling_Frame(int fnum)
{
	score1_ = 0;
	score2_ = 0;
	score3_ = 0;
	strike_ = false;
	spare_ = false;
	roll_one_ = false;
	roll_two_ = false;
	roll_three_ = false;
	bonus_ = 0;
	total_score_ = fnum;
	frame_num_ = fnum;
	frame_score_ = 0;

	next_frame_ = NULL;
	prev_frame_ = NULL;

}

Bowling_Frame::~Bowling_Frame()
{
	delete next_frame_;
}

Bowling_Frame* Bowling_Frame::next_frame() { return next_frame_; }
void Bowling_Frame::next_frame( Bowling_Frame * new_frame ) { next_frame_ = new_frame; }

Bowling_Frame* Bowling_Frame::prev_frame() { return prev_frame_; }
void Bowling_Frame::prev_frame( Bowling_Frame * new_frame ) { prev_frame_ = new_frame; }

int Bowling_Frame::score1()				{ return score1_; }
void Bowling_Frame::score1( int score )	{ score1_ = score; }

int Bowling_Frame::score2()				{ return score2_; }
void Bowling_Frame::score2( int score )	{ score2_ = score; }

int Bowling_Frame::score3()			   { return score3_; }

bool Bowling_Frame::strike() 			{ return strike_; }
void Bowling_Frame::strike(bool value )	{ strike_ = value; }

bool Bowling_Frame::spare() 			{ return spare_; }
void Bowling_Frame::spare(bool value )	{ spare_ = value; }

int Bowling_Frame::frame_num()
{
	return frame_num_;
}

int Bowling_Frame::frame_score()
{
	return frame_score_; 
}

void Bowling_Frame::recalc_score() {
	frame_score_ = score1_ + score2_ + score3_ + bonus_;
}

void Bowling_Frame::add_bonus(int pins) {
	bonus_ += pins;
	recalc_score();
}

void Bowling_Frame::apply_bonus(int pins, int roll_num) {
	Bowling_Frame * p = prev_frame_;

	if (!p) return;

	if (p->spare_ && roll_num == 1) p->add_bonus(pins);

	if (p->strike_ && (roll_num == 1 || roll_num == 2)) p->add_bonus(pins);

	Bowling_Frame * pp = p->prev_frame_;
	if (pp && roll_num == 1 && p->strike_ && pp->strike_) pp->add_bonus(pins);
}

void Bowling_Frame::update_scores()
{
	bool last = (frame_num_ == 10);

	if (!roll_one_)
	{
		std::uniform_int_distribution<std::mt19937::result_type> dist10(0, 10);

		score1_ = dist10(rng);
		roll_one_ = true;

		if(score1_ == 10) strike_ = true; 

		apply_bonus(score1_, 1);
	}
	else if ( (!strike_ || last) && !roll_two_ ) 	
	{
		int max_pins = (last && strike_) ? 10 : 10 - score1_;
		std::uniform_int_distribution<std::mt19937::result_type> distX(0, max_pins);
		score2_ = distX(rng); 
		roll_two_ = true;

		if (!strike_ && (score1_ + score2_) == 10) spare_ = true;

		apply_bonus(score2_, 2);
	}
	else if (last && !roll_three_ && (strike_ || spare_))
	{
		int max_pins;
		if (spare_) max_pins = 10;
		else if (score2_ == 10) max_pins = 10;
		else max_pins = 10 - score2_;

		std::uniform_int_distribution<std::mt19937::result_type> distZ(0, max_pins);
		score3_ = distZ(rng);
		roll_three_ = true;
	}
	else if (next_frame_) 	next_frame_->update_scores();

	recalc_score();
}


