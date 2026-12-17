// Drawing commands from programs/develop/libraries/gblib/example/example.c.
gb_bar (&b, 4, 8, 4, 12, 0xff0000); // red
gb_bar (&b, 10, 8, 4, 12, 0x00ff00); // green
gb_bar (&b, 16, 8, 4, 12, 0x0000ff); // blue

gb_line(&b, 4, 30, 50, 30, 0xffffff); // white line
gb_line(&b, 55, 4, 120, 60, 0xf0f033); // another line

gb_rect(&b, 65, 24, 100, 60, 0x2065ff); // rectangle

gb_circle(&b, 55, 95, 40, 0x20ff20); // circle
