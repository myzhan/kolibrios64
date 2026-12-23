// Exercise the same Russian draughts move generator and search used by Checkers.
#include <cassert>
#include <cstdio>
#include <cstring>

// position.h expects the caller's decimal writer from checkers.cpp.
static int itoa(char *out, int rank) {
    assert(rank>=1 && rank<=8);
    *out=char('0'+rank);
    return 1;
}
#include "../../user/checkers/position.h"
#include "../../user/checkers/player.h"

using Move = PlayWrite::PMv;
using Moves = TComputerPlayer::Z;

static bool same(const Position& a,const Position& b) {
    return a.wmove==b.wmove && !memcmp(a.SH,b.SH,sizeof a.SH);
}

static void replay(Position before,const Move& candidate) {
    int commit=1;
    assert(before.AMove(candidate.mv,-1,commit)>=0 && commit==0);
    assert(same(before,candidate.pos));
}

static void opening() {
    Move root{};
    for(int i=0;i<12;i++) {
        root.pos.Add(i,1);
        root.pos.Add(31-i,2);
    }
    assert(!root.pos.AllCanEat() && root.pos.AllCanMove());
    assert(root.pos.AChCell(20)==Position::AWColor);
    Moves moves(1); // Exercise expansion while generating moves.
    assert(!moves.FindAllMoves(root) && moves.narr==7);
    unsigned seen=0;
    for(int i=0;i<moves.narr;i++) {
        const Move& m=moves.array[i];
        assert(m.mv[0]==2 && m.mv[1]>=8 && m.mv[1]<12);
        assert(m.mv[2]>=12 && m.mv[2]<16);
        unsigned bit=1u<<((m.mv[1]-8)*4+m.mv[2]-12);
        assert(!(seen&bit));
        seen|=bit;
        replay(root.pos,m);
    }
    Move reply=moves.array[0];
    Position before=reply.pos;
    TComputerPlayer computer;
    srand(42);
    assert(computer.Move(reply)==1);
    replay(before,reply);

    PlayWrite record, empty;
    record=empty;
    Position untouched=root.pos;
    assert(untouched.AMove(moves.array[0].mv)>=0 && same(untouched,root.pos));
    record.Add(nullptr,root.pos);
    assert(record.Add(moves.array[0].mv)==0);
    PlayWrite branch(record);
    assert(branch.Add(reply.mv)==0);
    Position saved;
    assert(record.GetN()==2 && branch.GetN()==3);
    assert(record.GetPosL(saved)>0 && same(saved,before));
    assert(branch.GetPosL(saved)>0 && same(saved,reply.pos));
    assert(branch.ClearFrom(1)==1 && branch.GetN()==1);
    assert(branch.Add(moves.array[1].mv)==0);
    assert(branch.GetPosL(saved)>0 && same(saved,moves.array[1].pos));
    assert(record.GetPosL(saved)>0 && same(saved,before));
}

static void captures() {
    // (1,2) jumps over (2,3), then over (4,5) to (5,6).
    Move root{};
    root.pos.Add(8,1);
    root.pos.Add(3,1);
    root.pos.Add(13,2);
    root.pos.Add(22,4);
    assert(root.pos.AllCanEat() && root.pos.AChCell(3)==Position::AMustEat);
    const unsigned char quiet[]={2,8,12}, partial[]={2,8,17}, full[]={3,8,17,26};
    int commit=1;
    Position p=root.pos;
    assert(p.AMove(quiet,-1,commit)==Position::AMustEat && same(p,root.pos));
    commit=1;
    assert(p.AMove(partial,-1,commit)>=0 && commit==Position::AMustEatMore);
    assert(same(p,root.pos));
    TComputerPlayer computer;
    Move chosen=root;
    assert(computer.Move(chosen)==1 && !memcmp(chosen.mv,full,sizeof full));
    replay(root.pos,chosen);
    Position expected;
    expected.wmove=1;
    expected.Add(3,1);
    expected.Add(26,1);
    assert(same(chosen.pos,expected));
    assert(computer.Move(chosen)==0);

    // A man cannot walk backwards, but can capture backwards.
    p.Init();
    p.Add(17,1);
    const unsigned char back[]={2,17,13}, jump[]={2,17,8};
    commit=1;
    assert(p.AMove(back,-1,commit)==Position::AChBack);
    p.Add(13,2);
    commit=1;
    assert(p.AMove(jump,-1,commit)>=0 && commit==0);
    assert(p.SH[8]==1 && !p.SH[13] && !p.SH[17]);
}

static void promotion() {
    // (0,5) -> (2,7) crowns immediately. A flying king can jump
    // over (4,5) to any of the three empty squares beyond it.
    Move root{};
    root.pos.Add(20,1);
    root.pos.Add(24,2);
    root.pos.Add(22,2);
    Moves moves;
    assert(moves.FindAllMoves(root) && moves.narr==3);
    unsigned landings=0;
    for(int i=0;i<moves.narr;i++) {
        const Move& m=moves.array[i];
        assert(m.mv[0]==3 && m.mv[1]==20 && m.mv[2]==29);
        assert(m.pos.SH[m.mv[3]]==3 && !m.pos.SH[24] && !m.pos.SH[22]);
        landings|=1u<<m.mv[3];
        replay(root.pos,m);
    }
    assert(landings==((1u<<18)|(1u<<15)|(1u<<11)));
    root.pos.Reverse();
    Moves blue;
    assert(blue.FindAllMoves(root) && blue.narr==3);
    for(int i=0;i<blue.narr;i++) {
        const Move& m=blue.array[i];
        assert(m.pos.SH[m.mv[3]]==4);
        replay(root.pos,m);
    }
}

static void playouts() {
    TComputerPlayer computer;
    unsigned seed=19;
    for(int game=0;game<32;game++) {
        Move state{};
        for(int i=0;i<12;i++) {
            state.pos.Add(i,1);
            state.pos.Add(31-i,2);
        }
        for(int ply=0;ply<128;ply++) {
            Moves moves(1);
            moves.FindAllMoves(state);
            if(!moves.narr) break;
            for(int i=0;i<moves.narr;i++) {
                auto& m=moves.array[i];
                replay(state.pos,m);
                for(int depth=0;depth<=2;depth++)
                    assert(abs(computer.GetValue(m.pos,depth))<computer.win_val);
            }
            seed=seed*1664525u+1013904223u;
            state=moves.array[seed%moves.narr];
        }
    }
}

int main() {
    opening();
    captures();
    promotion();
    playouts();
    puts("PASS Checkers opening, AI, branching history, mandatory jumps and flying kings");
}
