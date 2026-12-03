/* mw_sdnm: the middleware's sound output through the NAOMI sound library's streams (mwNm 2.00):
   opens a port on a stream, copies the sound data into its buffers by the G2 bus's DMA, and sets its
   frequency, volume, pan and effects. */
#include "types.h"

typedef struct SNDG2HANDLE SNDG2HANDLE ;

extern void *memset( void *s, int c, unsigned long n ) ;
extern void *memcpy( void *dst, const void *src, unsigned long n ) ;
extern void mwRnaErrCallFunc( char *msg, ... ) ;
/* the sound library's calls, with nlsnd.h's parameter types */
extern void *nlsndStreamGetHdInfo( void *hd, Sint32 *size ) ;
extern void nlsndStreamSetHdInfo( Sint16 stream, void *hd ) ;
extern Uint32 nlsndStreamGetBufInfo( Sint16 stream, Sint16 side, Sint32 *size ) ;
extern Uint32 nlsndStreamGetFreq( Sint16 stream ) ;
extern Sint32 nlsndStreamGetBitSize( Sint16 stream ) ;
extern Sint32 nlsndStreamGetPlayPos( Sint16 stream ) ;
extern Sint16 nlsndStreamOpen( Sint16 type ) ;
extern void nlsndStreamClose( Sint16 stream ) ;
extern void nlsndStreamStart( Sint16 stream ) ;
extern void nlsndStreamStop( Sint16 stream ) ;
extern void nlsndStreamGenerateHdInfo( void *hd ) ;
extern void nlsndStreamSetHdOctFns( void *hd, Sint16 oct, Uint16 fns ) ;
extern void nlsndStreamSetHdChs( void *hd, Sint16 chs ) ;
extern void nlsndStreamSetHdVol( void *hd, Sint16 ch, Sint32 vol ) ;
extern void nlsndStreamSetHdPan( void *hd, Sint16 ch, Sint32 pan ) ;
extern void nlsndStreamSetHdBitSize( void *hd, Sint16 bits ) ;
extern void nlsndStreamSetHdFx( void *hd, Sint16 fxch, Sint16 fxlv ) ;
extern void nlsndStreamSetHdGain( void *hd, Sint32 gain ) ;
extern Sint32 nlsndStreamGetParam( void *hd, Sint32 param, Sint16 ch ) ;
extern void nlsndStreamChgVol( Sint16 stream, Sint16 ch, Sint16 vol ) ;
extern void nlsndStreamChgPan( Sint16 stream, Sint16 ch, Sint16 pan ) ;
extern void nlsndStreamTranspose( Sint16 stream, Sint16 oct ) ;
extern void nlsndStreamDetune( Sint16 stream, Sint16 fns ) ;
extern void nlsndStreamChgFx( Sint16 stream, Sint16 fxch, Sint16 fxlv ) ;
extern void nlsndStreamChgFilter( Sint16 stream, Sint16 cutoff, Sint16 q ) ;
extern SNDG2HANDLE *nlsndG2DmaHandleOpen( void ) ;
extern Sint32 nlsndG2DmaHandleClose( SNDG2HANDLE *handle ) ;
extern Sint32 nlsndG2DmaRequest( SNDG2HANDLE *handle, void *src, Uint32 dst, Sint32 size ) ;
extern Sint32 nlsndG2DmaGetStatus( SNDG2HANDLE *handle ) ;

#define MWNM_MAX_OBJ	8		/* the ports */
#define MWNM_MAX_STM	8		/* the streams' heads */
#define MWNM_MAX_CH	2
#define MWNM_HDSIZE	0x100
#define MWNM_SFREQ	44100		/* the frequency of octave 0 */
#define MWNM_VOL_MIN	( -959 )	/* the volume, in tenths of a decibel */
#define MWNM_FXLV_MIN	( -45 )
#define MWNM_G2_BUSY	0x100
#define MWNM_G2_DONE	0x101

/* the extra parameters of mwNmSetExPrm and mwNmGetExPrm */
#define MWNM_EXPRM_FX		0
#define MWNM_EXPRM_PITCH	1
#define MWNM_EXPRM_DRCTLEV	2
#define MWNM_EXPRM_FILTER	3
#define MWNM_EXPRM_HDINFO	4

/* a stream's head, in one of the blocks of mwg_nm_stm_hd */
typedef struct {
	Sint32		used ;
	void		*hd ;
} MWNM_SHD ;

typedef void *MWSND ;		/* a port, to its users */
typedef struct MWNM_VTBL MWNM_VTBL ;

/* a port */
typedef struct {
	MWNM_VTBL	*vtbl ;			/* 00 */
	Sint8		used ;			/* 04 */
	Sint8		hdset ;			/* 05: the head holds the parameters */
	Sint16		stm ;			/* 06: the stream */
	Sint32		maxnch ;		/* 08: the channels it was opened with */
	Sint32		nch ;			/* 0c */
	Sint32		bps ;			/* 10: the bits per sample */
	Sint32		sfreq ;			/* 14 */
	Sint32		play ;			/* 18 */
	MWNM_SHD	*shd ;			/* 1c */
	Uint32		buf[MWNM_MAX_CH] ;	/* 20: each channel's buffer in the sound memory */
	Sint32		bufsize ;		/* 28 */
	SNDG2HANDLE	*dma[MWNM_MAX_CH] ;	/* 2c: the copies of the data */
	SNDG2HANDLE	*dmaex[MWNM_MAX_CH] ;	/* 34: the copies past the buffer's end */
	Sint32		vol ;			/* 3c */
	Sint32		pan[MWNM_MAX_CH] ;	/* 40 */
	Sint32		fxch ;			/* 48 */
	Sint32		fxlv ;			/* 4c */
	Sint32		pitch ;			/* 50: in semitones */
	Sint32		detune ;		/* 54: in cents */
	Sint16		cutoff ;		/* 58 */
	Sint16		q ;			/* 5a */
	Sint32		drctlev ;		/* 5c */
	Sint8		hdset_save ;		/* 60: hdset, while stopped */
	Sint8		unk_61 ;
	Sint16		unk_62 ;
	Sint32		hdsize ;		/* 64 */
} MWNM_OBJ ;

/* the routines of a port, after the three of the interface every object has */
struct MWNM_VTBL {
	void	*QueryInterface ;
	void	*AddRef ;
	void	*Release ;
	void	( *ClosePort )( MWSND mwsnd ) ;
	void	( *Play )( MWSND mwsnd ) ;
	void	( *Stop )( MWSND mwsnd ) ;
	Sint32	( *GetBufSize )( MWSND mwsnd ) ;
	void	( *SetNumChan )( MWSND mwsnd, Sint32 nch ) ;
	Sint32	( *GetPlayPos )( MWSND mwsnd ) ;
	void	( *SetSfreq )( MWSND mwsnd, Sint32 sfreq ) ;
	Sint32	( *GetSfreq )( MWSND mwsnd ) ;
	void	( *SetBitPerSmpl )( MWSND mwsnd, Sint32 bps ) ;
	Sint32	( *GetBitPerSmpl )( MWSND mwsnd ) ;
	void	( *SetVol )( MWSND mwsnd, Sint32 vol ) ;
	Sint32	( *GetVol )( MWSND mwsnd ) ;
	void	( *SetPan )( MWSND mwsnd, Sint32 ch, Sint32 pan ) ;
	Sint32	( *GetPan )( MWSND mwsnd, Sint32 ch ) ;
	void	( *SetExPrm )( MWSND mwsnd, Sint32 id, Sint32 prm1, Sint32 prm2 ) ;
	void	( *GetExPrm )( MWSND mwsnd, Sint32 id, Sint32 *prm1, Sint32 *prm2 ) ;
	void	( *Trns )( MWSND mwsnd, Sint32 ch, Sint32 ofst, void *src, Sint32 len ) ;
	void	( *StopTrns )( MWSND mwsnd ) ;
	Sint32	( *GetTrnsStat )( MWSND mwsnd, Sint32 ch ) ;
	Sint32	( *AdjstBufPause )( MWSND mwsnd, Sint32 pos, Sint32 *ofst ) ;
	Sint32	( *AdjstBufDscrd )( MWSND mwsnd ) ;
} ;

/* the library's routines, after the same three */
typedef struct {
	void		*QueryInterface ;
	void		*AddRef ;
	void		*Release ;
	void		( *Init )( void ) ;
	void		( *Finish )( void ) ;
	MWNM_OBJ	*( *OpenPort )( Sint32 nch ) ;
} MWNM_LIB_VTBL ;

/* the octave of each 44100 / ( frequency + 1 ): the bits it takes */
static const Sint8 mwnm_oct_tbl[256] = {
	0, 1, 2, 2, 3, 3, 3, 3, 4, 4, 4, 4, 4, 4, 4, 4,
	5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5,
	6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6,
	6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6,
	7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7,
	7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7,
	7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7,
	7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7,
	8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
	8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
	8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
	8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
	8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
	8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
	8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
	8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
} ;

extern const char * volatile mwg_nm_build ;
extern MWNM_LIB_VTBL mwg_nmlib_vtbl ;
extern MWNM_VTBL mwg_nm_vtbl ;

MWNM_OBJ mwg_nm_obj[MWNM_MAX_OBJ] ;
Uint8 mwg_nm_stm_hd[MWNM_MAX_STM][MWNM_HDSIZE] ;
MWNM_SHD mwg_nm_shd_hn[MWNM_MAX_STM] ;

void mwNmInit( void )
{
	mwg_nm_build ;		/* keeps the banner in the link */
	memset( mwg_nm_stm_hd, 0, sizeof( mwg_nm_stm_hd ) ) ;
	memset( mwg_nm_shd_hn, 0, sizeof( mwg_nm_shd_hn ) ) ;
	memset( mwg_nm_obj, 0, sizeof( mwg_nm_obj ) ) ;
}

void mwNmFinish( void )
{
	memset( mwg_nm_stm_hd, 0, sizeof( mwg_nm_stm_hd ) ) ;
	memset( mwg_nm_shd_hn, 0, sizeof( mwg_nm_shd_hn ) ) ;
	memset( mwg_nm_obj, 0, sizeof( mwg_nm_obj ) ) ;
}

/* a head for the stream, in a free block */
MWNM_SHD *mwNmCreateStmHd( Sint16 stm )
{
	MWNM_SHD *shd ;
	Sint32 i ;

	if ( stm < 0 ) {
		return NULL ;
	}
	shd = NULL ;
	for ( i = 0 ; i < MWNM_MAX_STM ; i ++ ) {
		if ( mwg_nm_shd_hn[i].used == 0 ) {
			shd = &mwg_nm_shd_hn[i] ;
			shd->hd = mwg_nm_stm_hd[i] ;
			shd->used = 1 ;
			break ;
		}
	}
	return shd ;
}

void mwNmDestroyStmHd( MWNM_SHD *shd )
{
	if ( shd != NULL ) {
		memset( shd->hd, 0, MWNM_HDSIZE ) ;
		memset( shd, 0, sizeof( MWNM_SHD ) ) ;
		shd->used = 0 ;
	}
}

/* a free port */
MWNM_OBJ *mwlNmAlloc( void )
{
	MWNM_OBJ *nm ;
	Sint32 i ;

	nm = NULL ;
	for ( i = 0 ; i < MWNM_MAX_OBJ ; i ++ ) {
		if ( mwg_nm_obj[i].used == 0 ) {
			nm = &mwg_nm_obj[i] ;
			break ;
		}
	}
	return nm ;
}

/* closes the port's copies of its first nch channels */
void mwlNmCloseG2Dma( MWNM_OBJ *nm, Sint32 nch )
{
	Sint32 i ;

	for ( i = 0 ; i < nch ; i ++ ) {
		if ( nlsndG2DmaHandleClose( nm->dma[i] ) < 0 ) {
			mwRnaErrCallFunc( "E1227:Cannot close G2 DMA handle in mwSndOpenPort" ) ;
		}
		nm->dma[i] = NULL ;
		if ( nlsndG2DmaHandleClose( nm->dmaex[i] ) < 0 ) {
			mwRnaErrCallFunc( "E1227:Cannot close G2 DMA handle in mwSndOpenPort" ) ;
		}
		nm->dmaex[i] = NULL ;
	}
}

MWNM_OBJ *mwNmOpenPort( Sint32 nch )
{
	MWNM_OBJ *nm ;
	Sint32 i, j, size ;

	if ( nch < 1 || nch > MWNM_MAX_CH ) {
		mwRnaErrCallFunc( "E1221:Illigal parameter(NCH) in mwSndOpenPort" ) ;
		return NULL ;
	}
	nm = mwlNmAlloc() ;
	if ( nm == NULL ) {
		mwRnaErrCallFunc( "E1222:Not enough instance(MWSND) in mwSndOpenPort" ) ;
		return NULL ;
	}
	nm->vtbl = &mwg_nm_vtbl ;
	for ( i = 0 ; i < nch ; i ++ ) {
		nm->dma[i] = nlsndG2DmaHandleOpen() ;
		if ( nm->dma[i] == NULL ) {
			mwRnaErrCallFunc( "E1226:Cannot open G2 DMA handle in mwSndOpenPort" ) ;
			if( 0 ) mwRnaErrCallFunc( "E1226:Cannot open G2 DMA handle in mwSndOpenPort" ) ;	/* left out of the build */
			for ( j = 0 ; j < i ; j ++ ) {
				if ( nlsndG2DmaHandleClose( nm->dma[j] ) < 0 ) {
					mwRnaErrCallFunc( "E1227:Cannot close G2 DMA handle in mwSndOpenPort" ) ;
				}
				nm->dma[j] = NULL ;
			}
			return NULL ;
		}
	}
	for ( i = 0 ; i < nch ; i ++ ) {
		nm->dmaex[i] = nlsndG2DmaHandleOpen() ;
		if ( nm->dmaex[i] == NULL ) {
			mwRnaErrCallFunc( "E1226:Cannot open G2 DMA handle in mwSndOpenPort" ) ;
			for ( j = 0 ; j < i ; j ++ ) {
				if ( nlsndG2DmaHandleClose( nm->dmaex[j] ) < 0 ) {
					mwRnaErrCallFunc( "E1227:Cannot close G2 DMA handle in mwSndOpenPort" ) ;
				}
				nm->dmaex[j] = NULL ;
			}
			for ( j = 0 ; j < nch ; j ++ ) {
				if ( nlsndG2DmaHandleClose( nm->dma[j] ) < 0 ) {
					mwRnaErrCallFunc( "E1227:Cannot close G2 DMA handle in mwSndOpenPort" ) ;
				}
				nm->dma[j] = NULL ;
			}
			return NULL ;
		}
	}
	nm->stm = nlsndStreamOpen( nch ) ;
	if ( nm->stm < 0 || nm->stm > MWNM_MAX_STM - 1 ) {
		mwRnaErrCallFunc( "E1223:nlsndStreamOpen return illigal value in mwSndOpenPort" ) ;
		mwlNmCloseG2Dma( nm, nch ) ;
		return NULL ;
	}
	nm->shd = mwNmCreateStmHd( nm->stm ) ;
	if ( nm->shd == NULL ) {
		mwRnaErrCallFunc( "E1224:Cannot create SHDHN in mwSndOpenPort" ) ;
		nlsndStreamClose( nm->stm ) ;
		mwlNmCloseG2Dma( nm, nch ) ;
		return NULL ;
	}
	nlsndStreamGenerateHdInfo( nm->shd->hd ) ;
	nm->hdset_save = 0 ;
	nm->hdset = 0 ;
	nm->play = 0 ;
	nm->nch = nch ;
	nm->maxnch = nch ;
	for ( i = 0 ; i < nm->maxnch ; i ++ ) {
		nm->buf[i] = nlsndStreamGetBufInfo( nm->stm, i, &size ) ;
	}
	nm->bufsize = size ;
	nm->vol = 0 ;
	nm->fxch = 0 ;
	nm->fxlv = MWNM_FXLV_MIN ;
	nm->pitch = 0 ;
	nm->detune = 0 ;
	nm->cutoff = 0 ;
	nm->q = 0 ;
	nm->drctlev = 0 ;
	nm->unk_61 = -1 ;
	nm->unk_62 = -1 ;
	nm->used = 1 ;
	return nm ;
}

void mwNmClosePort( MWSND mwsnd )
{
	MWNM_OBJ *nm = mwsnd ;
	Sint32 i ;

	if ( nm == NULL ) {
		return ;
	}
	if ( nm->play != 0 ) {
		nlsndStreamStop( nm->stm ) ;
	}
	for ( i = 0 ; i < nm->maxnch ; i ++ ) {
		if ( nlsndG2DmaHandleClose( nm->dma[i] ) < 0 ) {
			mwRnaErrCallFunc( "E1228:Cannot close G2 DMA handle in mwSndClosePort" ) ;
		}
	}
	for ( i = 0 ; i < nm->maxnch ; i ++ ) {
		if ( nlsndG2DmaHandleClose( nm->dmaex[i] ) < 0 ) {
			mwRnaErrCallFunc( "E1228:Cannot close G2 DMA handle in mwSndClosePort" ) ;
		}
	}
	nlsndStreamClose( nm->stm ) ;
	mwNmDestroyStmHd( nm->shd ) ;
	nm->maxnch = 0 ;
	nm->nch = 0 ;
	memset( nm, 0, sizeof( MWNM_OBJ ) ) ;
	nm->used = 0 ;
}

void mwNmSetSfreq( MWSND mwsnd, Sint32 sfreq ) ;
void mwNmSetBitPerSmpl( MWSND mwsnd, Sint32 bps ) ;
void mwNmSetNumChan( MWSND mwsnd, Sint32 nch ) ;
void mwNmSetVol( MWSND mwsnd, Sint32 vol ) ;
void mwNmSetPan( MWSND mwsnd, Sint32 ch, Sint32 pan ) ;
void mwNmSetExPrm( MWSND mwsnd, Sint32 id, Sint32 prm1, Sint32 prm2 ) ;

void mwNmPlay( MWSND mwsnd )
{
	MWNM_OBJ *nm = mwsnd ;
	Sint32 i ;

	if ( nm->hdset == 0 ) {
		/* a head of its own: the parameters set so far go into it */
		nlsndStreamGenerateHdInfo( nm->shd->hd ) ;
		mwNmSetSfreq( mwsnd, nm->sfreq ) ;
		mwNmSetBitPerSmpl( mwsnd, nm->bps ) ;
		mwNmSetNumChan( mwsnd, nm->nch ) ;
		mwNmSetVol( mwsnd, nm->vol ) ;
		for ( i = 0 ; i < nm->nch ; i ++ ) {
			mwNmSetPan( mwsnd, i, nm->pan[i] ) ;
		}
		mwNmSetExPrm( mwsnd, MWNM_EXPRM_FX, nm->fxch, nm->fxlv ) ;
		mwNmSetExPrm( mwsnd, MWNM_EXPRM_PITCH, nm->pitch, nm->detune ) ;
		mwNmSetExPrm( mwsnd, MWNM_EXPRM_FILTER, nm->cutoff, nm->q ) ;
		mwNmSetExPrm( mwsnd, MWNM_EXPRM_DRCTLEV, nm->drctlev, 0 ) ;
	}
	for ( i = 0 ; i < 10000 ; i ++ ) {
	}
	nlsndStreamSetHdInfo( nm->stm, nm->shd->hd ) ;
	nlsndStreamStart( nm->stm ) ;
	nm->play = 1 ;
}

void mwNmStop( MWSND mwsnd )
{
	MWNM_OBJ *nm = mwsnd ;

	nlsndStreamStop( nm->stm ) ;
	nm->hdset_save = nm->hdset ;
	nm->hdset = 0 ;
	nm->play = 0 ;
}

/* the buffer's size in samples */
Sint32 mwNmGetBufSize( MWSND mwsnd )
{
	MWNM_OBJ *nm = mwsnd ;
	Sint32 size ;

	nm->buf[0] = nlsndStreamGetBufInfo( nm->stm, 0, &size ) ;
	nm->bufsize = size ;
	return size / nm->bps * 8 ;
}

void mwNmSetNumChan( MWSND mwsnd, Sint32 nch )
{
	MWNM_OBJ *nm = mwsnd ;

	nm->nch = nch ;
	nlsndStreamSetHdChs( nm->shd->hd, nch ) ;
	return ;
}

Sint32 mwNmGetPlayPos( MWSND mwsnd )
{
	MWNM_OBJ *nm = mwsnd ;

	return nlsndStreamGetPlayPos( nm->stm ) ;
}

/* the frequency as an octave below 44100 and a fraction of it, in 1024ths */
void mwNmSetSfreq( MWSND mwsnd, Sint32 sfreq )
{
	MWNM_OBJ *nm = mwsnd ;
	Sint32 oct, base, fns ;

	oct = mwnm_oct_tbl[MWNM_SFREQ / ( sfreq + 1 )] ;
	base = MWNM_SFREQ >> oct ;
	fns = ( ( sfreq - base ) << 10 ) / base ;
	nlsndStreamSetHdOctFns( nm->shd->hd, -oct & 15, fns & 0x3FF ) ;
	nm->sfreq = sfreq ;
}

Sint32 mwNmGetSfreq( MWSND mwsnd )
{
	MWNM_OBJ *nm = mwsnd ;

	return nm->sfreq = nlsndStreamGetFreq( nm->stm ) ;
}

void mwNmSetBitPerSmpl( MWSND mwsnd, Sint32 bps )
{
	MWNM_OBJ *nm = mwsnd ;

	nlsndStreamSetHdBitSize( nm->shd->hd, bps ) ;
	nm->bps = bps ;
}

Sint32 mwNmGetBitPerSmpl( MWSND mwsnd )
{
	MWNM_OBJ *nm = mwsnd ;

	return nm->bps = nlsndStreamGetBitSize( nm->stm ) ;
}

/* the volume in tenths of a decibel, from -95.9 to 0, as the stream's 0 to 127 */
void mwNmSetVol( MWSND mwsnd, Sint32 vol )
{
	MWNM_OBJ *nm = mwsnd ;
	Sint32 v, i ;

	nm->vol = vol ;
	if ( vol <= MWNM_VOL_MIN ) {
		v = 0 ;
	} else if ( vol >= 0 ) {
		v = 127 ;
	} else {
		v = ( vol * 255 - 128 ) / MWNM_VOL_MIN ;
		v = 127 - v * 2 ;
		if ( v > 127 ) {
			v = 127 ;
		} else if ( v < 0 ) {
			v = 0 ;
		}
	}
	if ( nm->play == 0 ) {
		for ( i = 0 ; i < nm->nch ; i ++ ) {
			nlsndStreamSetHdVol( nm->shd->hd, i, v ) ;
		}
	} else {
		for ( i = 0 ; i < nm->nch ; i ++ ) {
			nlsndStreamChgVol( nm->stm, i, v ) ;
		}
	}
}

/* a parameter of the stream's head */
Sint32 mwlNmGetInitPrm( MWSND mwsnd, Sint32 prm, Sint32 chno )
{
	MWNM_OBJ *nm = mwsnd ;
	Sint32 ch = chno ;		/* the channel, kept across the call */

	return nlsndStreamGetParam( nm->shd->hd, prm, ch ) ;
}

Sint32 mwNmGetVol( MWSND mwsnd )
{
	MWNM_OBJ *nm = mwsnd ;
	Sint32 v, vol ;

	v = mwlNmGetInitPrm( nm, 5, 0 ) ;
	if ( v <= 0 ) {
		vol = MWNM_VOL_MIN ;
	} else if ( v >= 127 ) {
		vol = 0 ;
	} else {
		vol = ( 127 - v ) / 2 ;
		vol = ( 128 - vol * -MWNM_VOL_MIN ) / 255 ;
	}
	nm->vol = vol ;
	return vol ;
}

/* the pan from -15 to 15; the stream takes the left's as 16 and over */
void mwNmSetPan( MWSND mwsnd, Sint32 ch, Sint32 pan )
{
	MWNM_OBJ *nm = mwsnd ;
	Sint32 p ;

	nm->pan[ch] = pan ;
	if ( pan < 0 ) {
		p = -pan | 16 ;
	} else {
		p = pan ;
	}
	if ( nm->play == 0 ) {
		nlsndStreamSetHdPan( nm->shd->hd, ch, p ) ;
	} else {
		nlsndStreamChgPan( nm->stm, ch, p ) ;
	}
}

Sint32 mwNmGetPan( MWSND mwsnd, Sint32 ch )
{
	MWNM_OBJ *nm = mwsnd ;

	nm->pan[ch] = mwlNmGetInitPrm( nm, 6, ch ) ;
	return nm->pan[ch] ;
}

/* the effect's channel and level, in decibels from -45 to 0 */
void mwlNmSetFx( MWSND mwsnd, Sint32 fxchno, Sint32 fxlv )
{
	Sint32 fxch = fxchno ;		/* the channel, kept across the call */
	MWNM_OBJ *nm = mwsnd ;
	Sint32 lv ;

	nm->fxch = fxch ;
	nm->fxlv = fxlv ;
	if ( fxlv < -42 ) {
		lv = 0 ;
	} else if ( fxlv >= 0 ) {
		lv = 15 ;
	} else {
		lv = fxlv / 3 + 15 ;
	}
	if ( nm->play == 0 ) {
		nlsndStreamSetHdFx( nm->shd->hd, fxch, lv ) ;
	} else {
		nlsndStreamChgFx( nm->stm, fxch, lv ) ;
	}
}

void mwlNmGetFx( MWSND mwsnd, Sint32 *fxch, Sint32 *fxlv )
{
	MWNM_OBJ *nm = mwsnd ;
	Sint32 ch, lv ;

	ch = mwlNmGetInitPrm( nm, 7, 0 ) ;
	lv = mwlNmGetInitPrm( nm, 8, 0 ) ;
	if ( lv <= 0 ) {
		*fxlv = MWNM_FXLV_MIN ;
	} else if ( lv >= 15 ) {
		*fxlv = 0 ;
	} else {
		*fxlv = ( lv - 15 ) * 3 ;
	}
	nm->fxch = *fxch = ch ;
	nm->fxlv = *fxlv ;
}

/* the pitch in semitones, from -64 to 63, and cents, from -99 to 99 */
void mwlNmSetPitch( MWSND mwsnd, Sint32 pitch, Sint32 detune )
{
	MWNM_OBJ *nm = mwsnd ;
	Sint32 fns, semi ;

	if ( pitch >= 63 ) {
		pitch = 63 ;
	}
	if ( pitch <= -64 ) {
		pitch = -64 ;
	}
	semi = nm->pitch = pitch ;	/* the semitones, kept across the division */
	if ( detune >= 99 ) {
		detune = 99 ;
	}
	if ( detune <= -99 ) {
		detune = -99 ;
	}
	nm->detune = detune ;
	fns = ( nm->detune << 6 ) / 100 ;
	nlsndStreamTranspose( nm->stm, semi ) ;
	nlsndStreamDetune( nm->stm, fns ) ;
}

void mwlNmGetPitch( MWSND mwsnd, Sint32 *pitch, Sint32 *detune )
{
	MWNM_OBJ *nm = mwsnd ;

	*pitch = nm->pitch ;
	*detune = nm->detune ;
}

void mwlNmSetFilter( MWSND mwsnd, Sint32 cutoff, Sint32 q )
{
	MWNM_OBJ *nm = mwsnd ;

	nm->cutoff = cutoff ;
	nm->q = q ;
	if ( cutoff <= 0 ) {
		cutoff = 0 ;
	} else if ( cutoff >= 127 ) {
		cutoff = 127 ;
	}
	if ( q <= 0 ) {
		q = 0 ;
	} else if ( q >= 31 ) {
		q = 31 ;
	}
	nlsndStreamChgFilter( nm->stm, cutoff, q ) ;
}

void mwlNmGetFilter( MWSND mwsnd, Sint32 *cutoff, Sint32 *q )
{
	MWNM_OBJ *nm = mwsnd ;

	nm->cutoff = mwlNmGetInitPrm( nm, 9, 0 ) ;
	nm->q = mwlNmGetInitPrm( nm, 10, 0 ) ;
	*cutoff = nm->cutoff ;
	*q = nm->q ;
}

/* the direct sound's level, in decibels from -45 to 0 */
void mwlNmSetDrctLev( MWSND mwsnd, Sint32 drctlev )
{
	MWNM_OBJ *nm = mwsnd ;
	Sint32 gain ;

	nm->drctlev = drctlev ;
	if ( drctlev < -42 ) {
		gain = 0 ;
	} else if ( drctlev >= 0 ) {
		gain = 15 ;
	} else {
		gain = drctlev / 3 + 15 ;
	}
	if ( nm->play == 0 ) {
		nlsndStreamSetHdGain( nm->shd->hd, gain ) ;
	}
}

Sint32 mwlNmGetDrctLev( MWSND mwsnd )
{
	MWNM_OBJ *nm = mwsnd ;

	return nm->drctlev ;
}

/* takes the head of the stream's data as the port's own */
void mwlNmSetHdInfo( MWSND mwsnd, void *hd )
{
	MWNM_OBJ *nm = mwsnd ;
	void *src ;
	Sint32 size ;

	if ( hd == NULL ) {
		nm->hdset = 0 ;
		return ;
	}
	src = nlsndStreamGetHdInfo( hd, &size ) ;
	if ( src == NULL ) {
		mwRnaErrCallFunc( "E1225:Cannot get header infomation in stream in mwSndSetHdInfo" ) ;
	}
	memcpy( nm->shd->hd, src, size ) ;
	nlsndStreamSetHdInfo( nm->stm, nm->shd->hd ) ;
	nm->hdsize = size ;
	nm->hdset = 1 ;
}

Sint32 mwlNmGetHdInfo( MWSND mwsnd )
{
	MWNM_OBJ *nm = mwsnd ;

	return nm->hdsize ;
}

void mwNmSetExPrm( MWSND mwsnd, Sint32 id, Sint32 prm1, Sint32 prm2 )
{
	if ( id == MWNM_EXPRM_FX ) {
		mwlNmSetFx( mwsnd, prm1, prm2 ) ;
	} else if ( id == MWNM_EXPRM_PITCH ) {
		mwlNmSetPitch( mwsnd, prm1, prm2 ) ;
	} else if ( id == MWNM_EXPRM_DRCTLEV ) {
		mwlNmSetDrctLev( mwsnd, prm1 ) ;
	} else if ( id == MWNM_EXPRM_FILTER ) {
		mwlNmSetFilter( mwsnd, prm1, prm2 ) ;
	} else if ( id == MWNM_EXPRM_HDINFO ) {
		mwlNmSetHdInfo( mwsnd, ( void * )prm1 ) ;
	}
}

void mwNmGetExPrm( MWSND mwsnd, Sint32 id, Sint32 *prm1, Sint32 *prm2 )
{
	if ( id == MWNM_EXPRM_FX ) {
		mwlNmGetFx( mwsnd, prm1, prm2 ) ;
	} else if ( id == MWNM_EXPRM_PITCH ) {
		mwlNmGetPitch( mwsnd, prm1, prm2 ) ;
	} else if ( id == MWNM_EXPRM_DRCTLEV ) {
		*prm1 = mwlNmGetDrctLev( mwsnd ) ;
		*prm2 = 0 ;
	} else if ( id == MWNM_EXPRM_FILTER ) {
		mwlNmGetFilter( mwsnd, prm1, prm2 ) ;
	} else if ( id == MWNM_EXPRM_HDINFO ) {
		*prm1 = mwlNmGetHdInfo( mwsnd ) ;
		*prm2 = 0 ;
	} else {
		*prm1 = 0 ;
		*prm2 = 0 ;
	}
}

/* reports what nlsndG2DmaRequest returned */
void mwlNmDmaReqErr( Sint32 err )
{
	if ( err == -1 ) {
		mwRnaErrCallFunc( "E1230:G2 DMA handle is NULL(nlsndG2DmaRequest)" ) ;
	} else if ( err == -2 ) {
		mwRnaErrCallFunc( "E1231:src is not in alignment with 32bytes(nlsndG2DmaRequest)" ) ;
	} else if ( err == -3 ) {
		mwRnaErrCallFunc( "E1232:dst is not in alignment with 32bytes(nlsndG2DmaRequest)" ) ;
	} else if ( err == -4 ) {
		mwRnaErrCallFunc( "E1233:size is not in alignment with 32bytes(nlsndG2DmaRequest)" ) ;
	} else if ( err == -5 ) {
		mwRnaErrCallFunc( "E1234:G2 DMA handle is busy(nlsndG2DmaRequest)" ) ;
	} else {
		mwRnaErrCallFunc( "E1235:nlsndG2DmaRequest return other error" ) ;
	}
}

/* copies len samples of the channel's data to ofst samples into its buffer */
void mwlNmTrnsDat( MWNM_OBJ *nm, Sint32 ch, Sint32 ofst, void *src, Sint32 len )
{
	Sint32 err, size ;
	Uint32 dst ;

	dst = nm->buf[ch] + ofst * nm->bps / 8 ;
	size = len * nm->bps / 8 ;
	err = nlsndG2DmaRequest( nm->dma[ch], src, dst, size ) ;
	if ( err < 0 ) {
		mwlNmDmaReqErr( err ) ;
	}
}

/* copies 32 bytes of it past the buffer's end */
void mwlNmTrnsEx( MWNM_OBJ *nm, Sint32 ch, Sint32 ofst, void *src )
{
	Sint32 err ;
	Uint32 dst ;

	dst = nm->buf[ch] + ofst * nm->bps / 8 ;
	err = nlsndG2DmaRequest( nm->dmaex[ch], src, dst, 32 ) ;
	if ( err < 0 ) {
		mwlNmDmaReqErr( err ) ;
	}
}

void mwNmTrns( MWSND mwsnd, Sint32 ch, Sint32 ofst, void *src, Sint32 len )
{
	MWNM_OBJ *nm = mwsnd ;
	Sint32 pos ;

	mwlNmTrnsDat( nm, ch, ofst, src, len ) ;
	if ( ofst == 0 ) {
		/* the start's samples again past the end, for the stream's interpolation */
		pos = ofst + nm->bufsize / nm->bps * 8 ;
		mwlNmTrnsEx( nm, ch, pos, src ) ;
	}
}

void mwNmStopTrns( MWSND mwsnd )
{
	MWNM_OBJ *nm = mwsnd ;

}

/* 1 while the channel's copy runs, 2 when it is done */
Sint32 mwNmGetTrnsStat( MWSND mwsnd, Sint32 ch )
{
	MWNM_OBJ *nm = mwsnd ;
	Sint32 stat, ret ;

	stat = nlsndG2DmaGetStatus( nm->dma[ch] ) ;
	if ( stat == MWNM_G2_BUSY ) {
		ret = 1 ;
	} else if ( stat == MWNM_G2_DONE ) {
		ret = 2 ;
	} else {
		mwRnaErrCallFunc( "E1229:nlsndG2DmaGetStatus return error in mwSndGetMblkStat" ) ;
		ret = 0 ;
	}
	return ret ;
}

void mwlNmCopySndToWrk( void )
{
}

Sint32 mwNmAdjstBufPause( MWSND mwsnd, Sint32 pos, Sint32 *ofst )
{
	MWNM_OBJ *nm = mwsnd ;

	nm->hdset = nm->hdset_save ;
	nm->hdset_save = 0 ;
	*ofst = 0 ;
	return 0 ;
}

Sint32 mwNmAdjstBufDscrd( MWSND mwsnd )
{
	MWNM_OBJ *nm = mwsnd ;

	return 0 ;
}

MWNM_LIB_VTBL *mwSndGetLibHn( void )
{
	return &mwg_nmlib_vtbl ;
}

const char * volatile mwg_nm_build = "\nmwNm Ver.2.00 Build:Apr 04 2000 21:56:18\n" ;

MWNM_LIB_VTBL mwg_nmlib_vtbl = {
	NULL, NULL, NULL, mwNmInit, mwNmFinish, mwNmOpenPort
} ;

MWNM_VTBL mwg_nm_vtbl = {
	NULL, NULL, NULL,
	mwNmClosePort, mwNmPlay, mwNmStop, mwNmGetBufSize, mwNmSetNumChan, mwNmGetPlayPos,
	mwNmSetSfreq, mwNmGetSfreq, mwNmSetBitPerSmpl, mwNmGetBitPerSmpl, mwNmSetVol, mwNmGetVol,
	mwNmSetPan, mwNmGetPan, mwNmSetExPrm, mwNmGetExPrm, mwNmTrns, mwNmStopTrns, mwNmGetTrnsStat,
	mwNmAdjstBufPause, mwNmAdjstBufDscrd
} ;
