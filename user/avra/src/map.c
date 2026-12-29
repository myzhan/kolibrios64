/* KolibriOS64 port of contrib/toolchain/avra/src/map.c. See ../README.md. */
/***********************************************************************
 *
 *  avra - Assembler for the Atmel AVR microcontroller series
 *
 *  Copyright (C) 1998-2004 Jon Anders Haugum, Tobias Weber
 *
 *  This program is free software; you can redistribute it and/or modify
 *  it under the terms of the GNU General Public License as published by
 *  the Free Software Foundation; either version 2 of the License, or
 *  (at your option) any later version.
 *
 *  This program is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *  GNU General Public License for more details.
 *
 *  You should have received a copy of the GNU General Public License
 *  along with this program; see the file COPYING.  If not, write to
 *  the Free Software Foundation, Inc., 59 Temple Place - Suite 330,
 *  Boston, MA 02111-1307, USA.
 *
 *
 *  Authors of avra can be reached at:
 *     email: jonah@omegav.ntnu.no, tobiw@suprafluid.com
 *     www: http://sourceforge.net/projects/avra
 */

char *Space(char *n);

void write_map_file(struct prog_info *pi)
{
    FILE *fp;
    struct label *label;

    if (!pi->map_on) {
      return;
    }

    fp = fopen(GET_ARG(pi->args, ARG_MAPFILE), "w");
    if( fp == NULL ) {
        pi->error_count++;
        fprintf(stderr,"Error: cannot create map file\n");
        return;
    }
    for(label = pi->first_constant; label; label = label->next)
        fprintf(fp,"%s%sC\t%04x\t%d\n",label->name,Space(label->name),label->value,label->value);

    for(label = pi->first_variable; label; label = label->next)
        fprintf(fp,"%s%sV\t%04x\t%d\n",label->name,Space(label->name),label->value,label->value);

    for(label = pi->first_label; label; label = label->next)
        fprintf(fp,"%s%sL\t%04x\t%d\n",label->name,Space(label->name),label->value,label->value);

    fprintf(fp,"\n");
    fclose(fp);
    return;
}

char *Space(char *n)
{
    int i;

    i = strlen(n);
    if( i < 1) return "\t\t\t";
    if( i < 8 ) return "\t\t";
    return "\t";
}

/* end of map.c */
