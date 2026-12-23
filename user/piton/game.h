/* Adapted from programs/games/piton/c_code.c. Regenerate with generate.py. */
void az_puts(const char *s, int x, int y)
{
unsigned i;
i = 0;
while (*(s+i))
	{
	az_putc(*(s+i), x+i*9, y);
	i++;
	}

}

void az_puti(int n, int x, int y)
{
char c;
int i = 0;
do
	{
	c = n % 10 + '0';
	az_putc(c, x-9*i, y);
	i++;
	}
	while ((n /= 10) > 0);
}

void clear()
{

int x, y;

for (y = 0; y < 32; y++)
	for (x = 0; x < 32; x++)
		M[x][y] = 0;

for (y = 0; y < 32; y++)
	{
	M[0][y] = 1;
	M[31][y] = 1;
	M[y][0] = 1;
	M[y][31] = 1;
	}
}

void put_z()
{
int i;

for (i = 0; i < len; i++)
	M[z[i].x][z[i].y] = 2;

}

void put_r()
{
M[r.x][r.y] = 3;
}

void rabbit_new()
{

for (int tries=0; tries<1024; tries++)
	{
	r.x = piton_rand()%29+1;
	r.y = piton_rand()%29+1;

	if (0 == M[r.x][r.y])
        return;
    }
    // Near a full board search all remaining cells, including row/column 30.
    for (int i=1; i<=30; i++)
        for (int j=1; j<=30; j++)
            if (!M[i][j]) { r.x=i; r.y=j; return; }
    mode=3;
}

void game_start()
{

clear();

v.x = 1;
v.y = 0;

len = 2;

z[0].x = 16;
z[0].y = 16;

z[1].x = 15;
z[1].y = 16;

put_z();
rabbit_new();
put_r();

}

void press_space()
{
az_puts("\355\340\346\354\350\362\345 \317\360\356\341\345\353", 10, 180);
az_puts("\367\362\356\341\373 \357\360\356\344\356\353\346\350\362\374", 10, 195);
}

void screen_draw()
{

int x, y;

switch ( mode)
	{
	case 0:
		bar(0, 0, scrw, scrh, 0xbb);
		az_puts("\317 \310 \322 \316 \315   0.3.1", 10, 60);
		az_puts("\360\345\354\345\351\352 \344\353\377 \316\321 \312\356\353\350\341\360\350", 10, 120);
		az_puts("\340\342\362\356\360: \300. \301\356\343\356\354\340\347", 10, 135);
		press_space();
		break;


	case 1:
		bar(0, 0, scrw, 16, 0xbb);
		az_puts("\316\327\312\310:", 10, 0);
		az_puti(len-2, 120, 0);
		for (y = 0; y < 32; y++)
			for (x = 0; x < 32; x++)
				bar(x*8, y*8+16, 8, 8, color[ M[x][y] ]);

		break;

	case 2:
		bar(0, 0, scrw, scrh, 0xbb0000);
		az_puts("\317 \300 \323 \307 \300", 10, 60);
		press_space();
		break;

	case 3:
		bar(0, 0, scrw, scrh, 0xee0000);
		az_puts("\312 \316 \315 \305 \326    \310 \303 \320 \333", 10, 60);

		return;
	};

}

int piton_move()
{
int i;
p_point tail = z[len-1];

for (i = len-1; i > 0; i--)
	{
	z[i].x = z[i-1].x;
	z[i].y = z[i-1].y;
	}

z[0].x += v.x;
z[0].y += v.y;

if ((1 == M[z[0].x][z[0].y])||(2 == M[z[0].x][z[0].y]))
	return -1;

if (3 == M[z[0].x][z[0].y])
	{
	z[len++] = tail;
    clear();
    put_z();
    rabbit_new();
    if (mode==1) put_r();
    return 1;
	}

clear();
put_r();
put_z();

return 0;
}

void key_event(int key)
{
switch (mode)
				{

				case 0:
					if (32 == key)
						{
						mode = 1;
						game_start();
						}
					break;

				case 1:
					switch (key)
						{
						case 27:
							mode = 0;
							break;
						case 32:
							mode = 2;
							break;
						case 178:
							if (0 == v.y)
								{
								v.x = 0;
								v.y = -1;
								}
							break;
						case 177:
							if (0 == v.y)
								{
								v.x = 0;
								v.y = 1;
								}
							break;
						case 176:
							if (0 == v.x)
								{
								v.x = -1;
								v.y = 0;
								}
							break;
						case 179:
							if (0 == v.x)
								{
								v.x = 1;
								v.y = 0;
								}
							break;
						};
					break;

				case 2:
					if (32 == key)
						mode = 1;
					break;

				};

}
