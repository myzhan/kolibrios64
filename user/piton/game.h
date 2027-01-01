/* Adapted from the supplied Piton 0.3.1 c_code.c by generate.py. */
typedef struct
{
signed char x;
signed char y;
} p_point;

//=====================================

const char STR_TITLE[] = {"Piton 0.3.1"};

int mode;

unsigned char M[32][32];
p_point z[32*32];
p_point v;
p_point r;
int len;

const unsigned color[] = {0xcccccc, 0xaa2222, 0x44bb, 0x7788aa};


//=====================================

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

//=====================================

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

//=====================================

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

//=====================================

void put_z()
{
int i;

for (i = 0; i < len; i++)
	M[z[i].x][z[i].y] = 2;

}

//=====================================

void put_r()
{
M[r.x][r.y] = 3;
}

//=====================================

void rabbit_new()
{

for (int tries = 0; tries < 1024; tries++)
	{
	r.x = piton_rand()%29+1;
	r.y = piton_rand()%29+1;

	if (0 == M[r.x][r.y])
		return;
	}
// Search the entire interior before declaring the board full.
for (int i = 1; i <= 30; i++)
	for (int j = 1; j <= 30; j++)
		if (!M[i][j]) { r.x = i; r.y = j; return; }
mode = 3;
}
//=====================================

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

//=====================================

void press_space()
{
az_puts("\355\340\346\354\350\362\345 \317\360\356\341\345\353", 10, 180);
az_puts("\367\362\356\341\373 \357\360\356\344\356\353\346\350\362\374", 10, 195);
}

//=====================================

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

//=====================================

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
	if (mode == 1) put_r();
	return 1;
	}


clear();
put_r();
put_z();

return 0;
}

//=====================================

void piton_init(unsigned time)
{
	seed = time << 8;
	mode = 0;
	screen_draw();
}

// A single transition, shared by the host checks and the native loop.
__attribute__((noinline))
int piton_tick(int key)
{
	int res;
	if (mode == 3) mode = 0;
	else if ( 1 == mode)
		{
		res = piton_move();

		if (-1 == res)
			mode = 3;

		}

	int before = mode;
	if (key)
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

	screen_draw();
	// The opening delay and the loss screen start after presentation.
	if (mode == 3) return 170;
	if (!before && mode == 1) return 30 + 7;
	return mode == 1 ? 7 : -1;
}

#ifdef PITON_NATIVE
void kol_main()
{
unsigned event, key;
int delay = -1;
kol_set_title(STR_TITLE, sizeof STR_TITLE - 1);
piton_init(kol_system_time_get());
wnd_draw();

for (;;)
	{
	if (delay >= 0) kol_sleep(delay);
	key = 0;
	event = kol_event_check(delay < 0);

	switch (event)
		{
		case 1:
			if (delay < 0) { wnd_draw(); continue; }
			break;

		case 2:
			key = (kol_key_get() & 0xff00)>>8;
			break;

		case 3:
			if ( 1 == (kol_btn_get() & 0xff00)>>8 )
				kol_exit();
			break;

		};
	delay = piton_tick(key);
	wnd_draw();
	}

}
#endif

//=====================================
