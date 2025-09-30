/***************************************************************************
 *   Copyright (C) $Year$ by $Author$   *
 *   $Email$   *
 *                                                                         *
 *   This program is free software; you can redistribute it and/or modify  *
 *   it under the terms of the GNU General Public License as published by  *
 *   the Free Software Foundation; either version 2 of the License, or     *
 *   (at your option) any later version.                                   *
 *                                                                         *
 *   This program is distributed in the hope that it will be useful,       *
 *   but WITHOUT ANY WARRANTY; without even the implied warranty of        *
 *   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the         *
 *   GNU General Public License for more details.                          *
 *                                                                         *
 *   You should have received a copy of the GNU General Public License     *
 *   along with this program; if not, write to the                         *
 *   Free Software Foundation, Inc.,                                       *
 *   59 Temple Place - Suite 330, Boston, MA  02111-1307, USA.             *
 ***************************************************************************/

/*********************************************************************

 1.  NAME Game of life


 2.  DESCRIPTION When executed, the program starts to run game of life with preset rules


 3.  VERSIONS
       Original:
         04/29/2022

       Version history:
       0.5.0 (alpha release, stable)

**********************************************************************/

/*-------------------------------------------------------------------*
*    HEADER FILES                                                    *
*--------------------------------------------------------------------*/
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

/*-------------------------------------------------------------------*
*    GLOBAL VARIABLES AND CONSTANTS                                  *
*--------------------------------------------------------------------*/
/* Control flags */


/* Global constants */
#define SIZE 30
#define DENSITY 8

/* Global variables */

/* Global structures */


/*-------------------------------------------------------------------*
*    FUNCTION PROTOTYPES                                             *
*--------------------------------------------------------------------*/
char    **make_map();
int    kill_or_live(char **map, int x, int y);
void    place_cell(char **map, int x, int y, int count);
void    update_map(char **map);
void    browse_map(char **map);

/*********************************************************************
*    MAIN PROGRAM                                                      *
**********************************************************************/

int main()
{
    char    **map = make_map();

    while (1)
    {
        update_map(map);
        browse_map(map);
        printf("\n");
        sleep(1);
    }
    return (0);
}
/*********************************************************************
*    FUNCTIONS                                                       *
**********************************************************************/


/*********************************************************************
	F U N C T I O N    D E S C R I P T I O N
---------------------------------------------------------------------
 NAME: make_map
 DESCRIPTION: Returns the map that is used in the game of life board
	Input:
	Output: map of gol
  Used global variables:
 REMARKS when using this function:
*********************************************************************/
char    **make_map()
{
    int        i;
    int        x;
    int        y = 0;
    char    **map;

    map = (char**)malloc(sizeof(char *) * 30);
    while (y < SIZE)
    {
        x = 0;
        map[y] = (char *)malloc(sizeof(char) * 31);
        while (x < SIZE)
        {
            i = rand() % DENSITY;
            if (i == 1)
                map[y][x] = 'o';
            else
                map[y][x] = '.';
            x++;
        }
        map[y][x] = '\0';
        y++;
    }
    return (map);
}

/*********************************************************************
	F U N C T I O N    D E S C R I P T I O N
---------------------------------------------------------------------
 NAME: kill_or_live
 DESCRIPTION: a rule setter -function for cells. Decides wether the cell lives or dies in the next frame
	Input:
	Output:
  Used global variables:
 REMARKS when using this function:
*********************************************************************/
int    kill_or_live(char **map, int x, int y)
{
    int    count = 0;

    if (x != 0)
    {
        if (map[y][x - 1] == 'o' || map[y][x - 1] == 'K')
            count++;
        if (y != 0)
        {
            if (map[y - 1][x - 1] == 'o' || map[y - 1][x - 1] == 'K')
                count++;
        }
    }
    if (map[y][x + 1] == 'o' || map[y][x + 1] == 'K')
        count++;
    if (y != 0 && (map[y - 1][x] == 'o' || map[y - 1][x] == 'K'))
        count++;
    if (y != 0 && (map[y - 1][x + 1] == 'o' || map[y - 1][x + 1] == 'K'))
        count++;
    if (y != 29)
    {
        if (x != 0 && (map[y + 1][x - 1] == 'o' || map[y + 1][x - 1] == 'K'))
            count++;
        if (map[y + 1][x] == 'o' || map[y + 1][x] == 'K')
            count++;
        if (map[y + 1][x + 1] == 'o' || map[y + 1][x + 1] == 'K')
            count++;
    }
    return (count);
}

/*********************************************************************
	F U N C T I O N    D E S C R I P T I O N
---------------------------------------------------------------------
 NAME: place_cell
 DESCRIPTION: places a cell
	Input:
	Output:
  Used global variables:
 REMARKS when using this function:
*********************************************************************/
void    place_cell(char **map, int x, int y, int count)
{
    if (map[y][x] == 'o' && (count < 2 || count > 3))
        map[y][x] = 'K';
    else if (map[y][x] == '.' && count == 3)
        map[y][x] = 'L';
}

/*********************************************************************
	F U N C T I O N    D E S C R I P T I O N
---------------------------------------------------------------------
 NAME: update_map
 DESCRIPTION: updates the next map
	Input:
	Output:
  Used global variables:
 REMARKS when using this function:
*********************************************************************/
void    update_map(char **map)
{
    int    x;
    int    y = 0;

    while (y < SIZE)
    {
        x = 0;
        while (map[y][x] != '\0')
        {
            place_cell(map, x, y, kill_or_live(map, x, y));
            x++;
        }
        y++;
    }
}

/*********************************************************************
	F U N C T I O N    D E S C R I P T I O N
---------------------------------------------------------------------
 NAME: browse_map
 DESCRIPTION: 
	Input:
	Output:
  Used global variables:
 REMARKS when using this function:
*********************************************************************/
void    browse_map(char **map)
{
    int    x;
    int    y = 0;

    while (y < SIZE)
    {
        x = 0;
        while (map[y][x] != '\0')
        {
            if (map[y][x] == 'K')
                map[y][x] = '.';
            if (map[y][x] == 'L')
                map[y][x] = 'o';
            printf("%c", map[y][x]);
            x++;
        }
        printf("\n");
        y++;
    }
}


