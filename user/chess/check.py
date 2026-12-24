#!/usr/bin/env python3
"""Run the same chess rules used by the C-- window without a desktop."""
from pathlib import Path
import subprocess
import tempfile

root = Path(__file__).resolve().parent
src = (root/'chess.cmm').read_text()
rules = src[src.index('byte board'):src.index('void draw()')]
probe = r"""
#include <assert.h>
typedef unsigned char byte;
""" + rules + r"""
static void play(int from,int to) {
    int old=turn;
    choose(from); choose(to);
    assert(turn!=old && held==-1);
}
static void empty(void) {
    reset_board();
    for(int i=0;i<64;i++) board[i]=0;
}
int main(void) {
    reset_board();
    int count=0;
    for(int i=0;i<64;i++) for(int j=0;j<64;j++) count+=legal_move(i,j);
    assert(count==20);
    play(53,45); play(12,28); play(54,38); play(3,39);
    assert(check_now && finished && turn);
    choose(52); assert(held==-1);
    reset_board();
    play(52,36); play(8,16); play(36,28); play(11,27);
    assert(ep==19 && legal_move(28,19) && board[27]==7);
    play(28,19); assert(!board[27] && board[19]==1 && ep==-1);
    empty(); board[60]=6; board[56]=4; board[4]=12;
    board[57]=2; assert(!legal_move(60,58)); board[57]=0;
    board[12]=10; assert(!legal_move(60,58)); board[12]=0;
    board[11]=10; assert(!legal_move(60,58)); board[11]=0;
    play(60,58); assert(board[59]==4 && !board[56]);
    empty(); board[0]=12; board[18]=6; board[17]=5; turn=0;
    evaluate_position(); assert(!check_now && finished);
    empty(); board[60]=6; board[7]=12; board[8]=1;
    play(8,0); assert(board[0]==5 && check_now);
    return 0;
}
"""
with tempfile.TemporaryDirectory() as folder:
    binary = Path(folder)/'rules'
    subprocess.run(['cc','-std=c11','-x','c','-','-o',binary],input=probe,text=True,check=True)
    subprocess.run([binary],check=True)
print('PASS Chess opening, mate, en passant, castling, stalemate and promotion')
