// NiFrameRate.cpp -- the application framework's frame-rate overlay

#include "NiRTLib.h"
#include <math.h>
#include <string.h>

// ahead of NiCamera.h: retail registers the three property classes (0x7BC910,
// 0x7BC940, 0x7BC950) before NiAVObject (0x7BC960)
#include "NiAlphaProperty.h"
#include "NiTextureModeProperty.h"
#include "NiVertexColorProperty.h"
#include "NiCamera.h"
#include "NiScreenPolygon.h"
// behind NiCamera.h: registered after NiCamera (0x7BCA00, 0x7BCF40)
#include "NiTextureProperty.h"
// behind the engine's headers: DamageTool.exe's initialiser numbers count NiFrameRate's two
// static members after NiTextureProperty's registration
#include "NiFrameRate.h"
#include "NiSystem.h"
#include "renderer/NiImage.h"
#include "NiRawImageData.h"

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x007bc8c0 _$E56
// FUNCTION: STBC 0x007bc8d0 _$E60
// FUNCTION: STBC 0x007bc8e0 _$E64
// FUNCTION: STBC 0x007bc8f0 _$E68
// FUNCTION: STBC 0x007bc900 _$E72
// FUNCTION: STBC 0x007bc910 _$E77
// FUNCTION: STBC 0x007bc940 _$E82
// FUNCTION: STBC 0x007bc950 _$E87
// FUNCTION: STBC 0x007bc960 _$E109
// FUNCTION: STBC 0x007bc970 _$E113
// FUNCTION: STBC 0x007bc980 _$E124
// FUNCTION: STBC 0x007bc9b0 _$E138
// FUNCTION: STBC 0x007bc9c0 _$E143
// FUNCTION: STBC 0x007bc9d0 _$E152
// FUNCTION: STBC 0x007bc9e0 _$E156
// FUNCTION: STBC 0x007bc9f0 _$E163
// FUNCTION: STBC 0x007bca00 _$E170
// FUNCTION: STBC 0x007bcf40 _$E175

// The <iostream> quads (ios_base::Init, _Winit) and the locale-id guard.
// FUNCTION: STBC 0x007bc920 _$E189
// FUNCTION: STBC 0x007bc840 _$E17
// FUNCTION: STBC 0x007bc860 _$E15
// FUNCTION: STBC 0x007bc870 _$E23
// FUNCTION: STBC 0x007bc890 _$E21

// the glyphs' rows, top first; bit 0 is the left column
// DATA: STBC 0x97654C
unsigned short NiFrameRate::numberBits[GLYPHS][16] = {
	{ 0x003C, 0x007E, 0x00E7, 0x00C3, 0x00C3, 0x00C3, 0x00C3, 0x00C3, 0x00C3, 0x00C3, 0x00C3, 0x00C3, 0x00C3, 0x00E7, 0x007E, 0x003C },
	{ 0x0018, 0x0038, 0x0078, 0x0018, 0x0018, 0x0018, 0x0018, 0x0018, 0x0018, 0x0018, 0x0018, 0x0018, 0x0018, 0x0018, 0x0018, 0x003C },
	{ 0x001C, 0x003E, 0x00E7, 0x00C3, 0x0083, 0x0003, 0x0003, 0x0003, 0x0006, 0x000C, 0x001C, 0x0030, 0x0070, 0x00E0, 0x00FF, 0x00FF },
	{ 0x003C, 0x007E, 0x00E7, 0x00C3, 0x0003, 0x0003, 0x0006, 0x001C, 0x001C, 0x0006, 0x0003, 0x0003, 0x00C3, 0x00E7, 0x007E, 0x003C },
	{ 0x000E, 0x001E, 0x001E, 0x0036, 0x0066, 0x0066, 0x00C6, 0x00FF, 0x00FF, 0x0006, 0x0006, 0x0006, 0x0006, 0x0006, 0x0006, 0x000F },
	{ 0x00FF, 0x00FF, 0x00C0, 0x00C0, 0x00C0, 0x00C0, 0x00FC, 0x00FE, 0x0087, 0x0003, 0x0003, 0x0003, 0x0003, 0x00C6, 0x00FE, 0x0078 },
	{ 0x003C, 0x007E, 0x00E7, 0x00C3, 0x00C0, 0x00C0, 0x00C0, 0x00C0, 0x00FC, 0x00FE, 0x00E7, 0x00C3, 0x00C3, 0x00E7, 0x007E, 0x003C },
	{ 0x00FF, 0x00FF, 0x0083, 0x0003, 0x0006, 0x0006, 0x000C, 0x000C, 0x0018, 0x0018, 0x0030, 0x0030, 0x0060, 0x0060, 0x00C0, 0x00C0 },
	{ 0x003C, 0x007E, 0x00E7, 0x00C3, 0x00C3, 0x00C3, 0x0066, 0x003C, 0x003C, 0x0066, 0x00C3, 0x00C3, 0x00C3, 0x00E7, 0x007E, 0x003C },
	{ 0x003C, 0x007E, 0x00C7, 0x00C3, 0x00C3, 0x00C3, 0x00E7, 0x007F, 0x003B, 0x0003, 0x0003, 0x0003, 0x0003, 0x0003, 0x0003, 0x0003 },
	{ 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000 }
};

// the texture coordinates of a polygon's corners; the glyphs' bit order
// mirrors them
// FUNCTION: STBC 0x007bb3e0 _$E180
// DATA: STBC 0x9A0C90
NiPoint2 NiFrameRate::screenUVs[4] = {
	NiPoint2( 1.0f, 1.0f ),
	NiPoint2( 0.0f, 1.0f ),
	NiPoint2( 0.0f, 0.0f ),
	NiPoint2( 1.0f, 0.0f )
};

/*
================
NiFrameRate::NiFrameRate
================
*/
// FUNCTION: STBC 0x7BB440
NiFrameRate::NiFrameRate() {
	int i;
	for ( i = 0; i < GLYPHS; i++ ) {
		glyphs[i] = 0;
	}
	for ( i = 0; i < DIGITS; i++ ) {
		polygons[i] = 0;
	}
	display = false;
	alphaProperty = 0;
	textureModeProperty = 0;
	vertexColorProperty = 0;

	samples = 0;
	sumTime = 0.0;
	sumTimeSquared = 0.0;
	firstSample = true;
	startTime = 0.0;
	lastTime = 0.0;
	recentIndex = 0;
	frameRate = 0;
	histogramSize = 0;
	histogram = NULL;

	left = 0.9f;
	top = 0.935f;
	digitWidth = 0.025f;
	digitHeight = 0.05f;
	digitSpacing = 0.005f;
	SetColor( NiColorA( 1.0f, 1.0f, 1.0f, 1.0f ) );
}

/*
================
NiFrameRate::~NiFrameRate
================
*/
// FUNCTION: STBC 0x7BB630
NiFrameRate::~NiFrameRate() {
	if ( histogram ) {
		delete [] histogram;
	}
	DeleteScreenPolys();
	DeleteProperties();
}

/*
================
NiFrameRate::Init
================
*/
// FUNCTION: STBC 0x7BB7C0
void NiFrameRate::Init( bool display_, int histogramSize_ ) {
	DeleteScreenPolys();
	DeleteProperties();
	if ( histogram ) {
		delete [] histogram;
	}
	histogram = NULL;

	if ( display_ ) {
		SetupProperties();
		SetScreenPolyCoords();
		CreateScreenPolys();
	}

	histogramSize = histogramSize_;
	if ( histogramSize_ ) {
		histogram = new unsigned int[histogramSize_];
		if ( !histogram ) {
			histogramSize = 0;
		} else {
			memset( histogram, 0, histogramSize * sizeof( unsigned int ) );
		}
	}

	display = display_;
	samples = 0;
	sumTime = 0.0;
	sumTimeSquared = 0.0;
	firstSample = true;
	startTime = 0.0;
	lastTime = 0.0;
	recentIndex = 0;
	frameRate = 0;
	minTime = 100000.0;
	maxTime = -100000.0;
}

/*
================
NiFrameRate::Shutdown
================
*/
// FUNCTION: STBC 0x7BB9A0
void NiFrameRate::Shutdown() {
	if ( histogram ) {
		delete [] histogram;
	}
	histogram = NULL;
	DeleteScreenPolys();
	DeleteProperties();
}

/*
================
NiFrameRate::AddToCamera

Hands the polygons to the camera, when Init built them.
================
*/
// FUNCTION: STBC 0x7BBAA0
void NiFrameRate::AddToCamera( NiCamera *camera ) {
	if ( display ) {
		for ( int i = 0; i < DIGITS; i++ ) {
			camera->AttachScreenPoly( polygons[i] );
		}
	}
}

/*
================
NiFrameRate::RemoveFromCamera
================
*/
// FUNCTION: STBC 0x7BBAF0
void NiFrameRate::RemoveFromCamera( NiCamera *camera ) {
	if ( display ) {
		for ( int i = 0; i < DIGITS; i++ ) {
			camera->DetachScreenPoly( polygons[i] );
		}
	}
}

/*
================
NiFrameRate::SetScreenPolyCoords

Lays the digits out from the left, most significant first: the last
polygon is the leftmost.
================
*/
// FUNCTION: STBC 0x7BBB40
void NiFrameRate::SetScreenPolyCoords() {
	float x = left;

	vertices[2][0] = NiPoint3( x, top, 0.0f );
	vertices[2][1] = NiPoint3( x + digitWidth, top, 0.0f );
	vertices[2][2] = NiPoint3( x + digitWidth, top + digitHeight, 0.0f );
	vertices[2][3] = NiPoint3( x, top + digitHeight, 0.0f );
	x = x + ( digitSpacing + digitWidth );

	vertices[1][0] = NiPoint3( x, top, 0.0f );
	vertices[1][1] = NiPoint3( x + digitWidth, top, 0.0f );
	vertices[1][2] = NiPoint3( x + digitWidth, top + digitHeight, 0.0f );
	vertices[1][3] = NiPoint3( x, top + digitHeight, 0.0f );
	x = x + ( digitSpacing + digitWidth );

	vertices[0][0] = NiPoint3( x, top, 0.0f );
	vertices[0][1] = NiPoint3( x + digitWidth, top, 0.0f );
	vertices[0][2] = NiPoint3( x + digitWidth, top + digitHeight, 0.0f );
	vertices[0][3] = NiPoint3( x, top + digitHeight, 0.0f );
}

/*
================
CreateGlyphImage

Draws a glyph's 16 rows into an 8x16 image, white where a bit is set and
clear elsewhere (invented, name and extent). Retail shows the inline level:
SetupProperties calls NiRawImageData::operator() (cost 47) out of line at
0x7BBDA6 and then expands costlier inlines, glyphs[i]'s operator= (93,
0x7BBE70) and NiAlphaProperty's constructor (138, 0x7BBEC5). The top-level
budget never rises, so the call sat one level down; drawn in place,
operator() is expanded. The NULL result has its own arm (0x7BBD73).
================
*/
static NiRawImageData *CreateGlyphImage( unsigned short *rows ) {
	NiRawImageData *raw = new NiRawImageData( NiRawImageData::FORMAT_RGBA, 8, 16 );
	if ( !raw ) {
		return NULL;
	}
	for ( unsigned short y = 0; y < 16; y++ ) {
		unsigned short row = rows[y];
		unsigned short bit = 1;
		for ( unsigned short x = 0; x < 8; x++ ) {
			unsigned char *pixel = ( *raw )( x, y );
			if ( row & bit ) {
				pixel[0] = pixel[1] = pixel[2] = pixel[3] = 0xFF;
			} else {
				pixel[0] = pixel[1] = pixel[2] = pixel[3] = 0;
			}
			bit <<= 1;
		}
	}
	return raw;
}

/*
================
NiFrameRate::SetupProperties

Makes a texture of each glyph and the properties the polygons share.
================
*/
// FUNCTION: STBC 0x7BBD00
void NiFrameRate::SetupProperties() {
	for ( int i = 0; i < GLYPHS; i++ ) {
		NiRawImageData *raw = CreateGlyphImage( numberBits[i] );
		NiTextureProperty *texture = NULL;
		if ( raw ) {
			texture = new NiTextureProperty;
			if ( texture ) {
				NiImage *image = NiImage::Create( raw, NiImage::NO, NiImage::TEX_DEFAULT, NiImage::FLAG_DEFAULT );
				if ( image ) {
					texture->SetImage( image );
				} else {
					delete texture;
					texture = NULL;
				}
			}
		}
		glyphs[i] = texture;
	}

	alphaProperty = new NiAlphaProperty;
	if ( alphaProperty ) {
		alphaProperty->SetAlphaBlending( true );
		alphaProperty->SetSrcBlendMode( NiAlphaProperty::ALPHA_SRCALPHA );
		alphaProperty->SetDestBlendMode( NiAlphaProperty::ALPHA_INVSRCALPHA );
	}

	textureModeProperty = new NiTextureModeProperty;
	if ( textureModeProperty ) {
		textureModeProperty->SetFilterMode( NiTextureModeProperty::FILTER_NEAREST );
	}

	vertexColorProperty = new NiVertexColorProperty;
	if ( vertexColorProperty ) {
		vertexColorProperty->SetSourceMode( NiVertexColorProperty::SOURCE_EMISSIVE );
		vertexColorProperty->SetLightingMode( NiVertexColorProperty::LIGHTING_E );
	}
}

/*
================
NiFrameRate::DeleteProperties
================
*/
// FUNCTION: STBC 0x7BC0A0
void NiFrameRate::DeleteProperties() {
	for ( int i = 0; i < GLYPHS; i++ )
		glyphs[i] = 0;
	alphaProperty = 0;
	textureModeProperty = 0;
	vertexColorProperty = 0;
}

/*
================
NiFrameRate::CreateScreenPolys

The polygons start out blank.
================
*/
// FUNCTION: STBC 0x7BC160
void NiFrameRate::CreateScreenPolys() {
	NiColorA colors[4];
	int i;
	for ( i = 0; i < 4; i++ ) {
		colors[i] = color;
	}

	for ( i = 0; i < DIGITS; i++ ) {
		NiScreenPolygon *polygon = new NiScreenPolygon( 4, vertices[i], screenUVs, colors );
		if ( polygon ) {
			polygon->GetPropertyState()->Reset();
			polygon->GetPropertyState()->SetProperty( glyphs[BLANK_GLYPH] );
			polygon->GetPropertyState()->SetProperty( alphaProperty );
			polygon->GetPropertyState()->SetProperty( textureModeProperty );
			polygon->GetPropertyState()->SetProperty( vertexColorProperty );
			polygons[i] = polygon;
		}
	}
}

/*
================
NiFrameRate::DeleteScreenPolys
================
*/
// FUNCTION: STBC 0x7BC350
void NiFrameRate::DeleteScreenPolys() {
	for ( int i = 0; i < DIGITS; i++ ) {
		if ( polygons[i] ) {
			polygons[i]->GetPropertyState()->Reset();
		}
		polygons[i] = 0;
	}
}

/*
================
NiFrameRate::TakeSample

The displayed rate counts the frames of the last RECENT_SAMPLES samples;
the histogram bins the rate of this frame alone.
================
*/
// FUNCTION: STBC 0x7BC3A0
void NiFrameRate::TakeSample() {
	double time = NiGetCurrentTimeInSec();
	if ( firstSample ) {
		startTime = time;
		lastTime = time;
		firstSample = false;
		return;
	}

	samples++;
	recentTimes[recentIndex] = time;
	recentIndex = ( recentIndex + 1 ) % RECENT_SAMPLES;
	if ( samples >= RECENT_SAMPLES ) {
		frameRate = (int)( ( RECENT_SAMPLES - 1 ) / ( time - recentTimes[recentIndex] ) + 0.5 );
	}

	double frameTime = time - lastTime;
	sumTime += frameTime;
	sumTimeSquared += frameTime * frameTime;
	lastTime = time;
	if ( frameTime < minTime ) {
		minTime = frameTime;
	}
	if ( frameTime > maxTime ) {
		maxTime = frameTime;
	}

	if ( histogram ) {
		int bin = (int)( 1.0 / frameTime );
		if ( bin >= (int)histogramSize ) {
			bin = histogramSize - 1;
		}
		if ( bin < 0 ) {
			bin = 0;
		}
		histogram[bin]++;
	}
}

/*
================
NiFrameRate::GetStats

The deviation of the rate is the spread between the rates one deviation
of the frame time either side of the average frame time.
================
*/
// FUNCTION: STBC 0x7BC4C0
void NiFrameRate::GetStats( double &averageRate, double &rateDeviation, double &minRate, double &maxRate,
							int *histogram_ ) {
	double average;
	double deviation;

	averageRate = rateDeviation = 0.0;

	if ( samples == 0 ) {
		return;
	}

	average = samples / ( lastTime - startTime );
	deviation = 0.0;

	// the standard deviation, statement for statement as Gamebryo 1.2.2's
	// NiFrameRate::GetStats (NiFrameRate.cpp) computes it: the time deviation
	// declared first and then assigned, subtracted, divided and rooted in
	// three statements. Its initialised form (double timeDeviation = ...)
	// schedules the divisor's store after the subtraction, where retail
	// stores it first.
	if ( samples > 1 ) {
		double averageTime;
		double timeDeviation;

		averageTime = 1.0 / average;

		timeDeviation = ( samples * sumTimeSquared ) - ( sumTime * sumTime );
		timeDeviation /= samples * ( samples - 1 );
		timeDeviation = sqrt( timeDeviation );

		deviation = ( 2.0 * timeDeviation ) / ( ( averageTime - timeDeviation ) * ( averageTime + timeDeviation ) );
	}

	averageRate = average;
	rateDeviation = deviation;
	minRate = 1.0 / maxTime;
	maxRate = 1.0 / minTime;

	if ( histogram_ ) {
		memcpy( histogram_, histogram, histogramSize * sizeof( unsigned int ) );
	}
}

/*
================
NiFrameRate::Update

Shows the rate's last three digits; leading zeros are blank, and so is a
rate of zero.
================
*/
// FUNCTION: STBC 0x7BC5D0
void NiFrameRate::Update() {
	if ( !display ) {
		return;
	}

	int digits[DIGITS];
	int value = frameRate;
	int i;
	for ( i = 0; i < DIGITS; i++ ) {
		digits[i] = value % 10;
		value /= 10;
	}

	bool blank[DIGITS];
	blank[0] = blank[1] = blank[2] = false;
	for ( i = DIGITS - 1; i >= 0; i-- ) {
		if ( digits[i] != 0 ) {
			break;
		}
		blank[i] = true;
	}

	for ( i = 0; i < DIGITS; i++ ) {
		if ( polygons[i] ) {
			polygons[i]->GetPropertyState()->Reset();
			if ( blank[i] ) {
				polygons[i]->SetProperty( glyphs[BLANK_GLYPH] );
			} else {
				polygons[i]->SetProperty( glyphs[digits[i]] );
			}
			polygons[i]->SetProperty( alphaProperty );
			polygons[i]->SetProperty( textureModeProperty );
			polygons[i]->SetProperty( vertexColorProperty );
		}
	}
}
