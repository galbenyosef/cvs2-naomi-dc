/* The background colour behind the polygons, by number. */
#include "system.h"
#include "scr.h"
#include "work.h"

/* each number's colour */
static Uint32 back_color_tbl[24] = {
	0x00000000, 0xffffffff, 0xff7f3f3f, 0xff3f3f7f, 0xff000000, 0xff000000, 0xff000000, 0xff000000,
	0xff000000, 0xff000000, 0xff000000, 0xff000000, 0xff000000, 0xff000000, 0xff000000, 0xff000000,
	0xff000000, 0xff000000, 0xff000000, 0xff000000, 0xff000000, 0xff000000, 0xff000000, 0xff000000
} ;

/****************************************************************/
/*			Colour no, behind everything						*/
/****************************************************************/
void bg_set( int no )
{
	bg_type = no ;
	nlSetBackColorZ( back_color_tbl[no], back_color_tbl[no], back_color_tbl[no], 10000000.0f ) ;
}
