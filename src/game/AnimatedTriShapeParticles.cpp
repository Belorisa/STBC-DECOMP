/*
===============================================================================

	AnimatedTriShapeParticles.cpp

===============================================================================
*/

#include <iostream>
#include "NiMain.h"
#include "AnimatedTriShapeParticles.h"
#include "NiCamera.h"
#include "TextureAnimManager.h"
#include "NiListener.h"
#include "NiSoundSystem.h"
#include "NiSource.h"

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x004da5d0 _$E445
// FUNCTION: STBC 0x004da5f0 _$E444

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x004da130 _$E32
// FUNCTION: STBC 0x004da140 _$E29
// FUNCTION: STBC 0x004da150 _$E31
// FUNCTION: STBC 0x004da160 _$E30
// FUNCTION: STBC 0x004da170 _$E38
// FUNCTION: STBC 0x004da180 _$E35
// FUNCTION: STBC 0x004da190 _$E37
// FUNCTION: STBC 0x004da1a0 _$E36

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x004da1b0 _$E68
// FUNCTION: STBC 0x004da1c0 _$E67
// FUNCTION: STBC 0x004da1d0 _$E72
// FUNCTION: STBC 0x004da1e0 _$E71
// FUNCTION: STBC 0x004da1f0 _$E76
// FUNCTION: STBC 0x004da200 _$E75
// FUNCTION: STBC 0x004da210 _$E80
// FUNCTION: STBC 0x004da220 _$E79
// FUNCTION: STBC 0x004da230 _$E84
// FUNCTION: STBC 0x004da240 _$E83
// FUNCTION: STBC 0x004da250 _$E88
// FUNCTION: STBC 0x004da260 _$E87
// FUNCTION: STBC 0x004da270 _$E110
// FUNCTION: STBC 0x004da280 _$E109
// FUNCTION: STBC 0x004da290 _$E117
// FUNCTION: STBC 0x004da2a0 _$E116
// FUNCTION: STBC 0x004da2b0 _$E130
// FUNCTION: STBC 0x004da2c0 _$E129
// FUNCTION: STBC 0x004da2d0 _$E135
// FUNCTION: STBC 0x004da2e0 _$E134
// FUNCTION: STBC 0x004da2f0 _$E142
// FUNCTION: STBC 0x004da300 _$E141
// FUNCTION: STBC 0x004da310 _$E146
// FUNCTION: STBC 0x004da320 _$E145
// FUNCTION: STBC 0x004da330 _$E150
// FUNCTION: STBC 0x004da340 _$E149
// FUNCTION: STBC 0x004da350 _$E157
// FUNCTION: STBC 0x004da360 _$E156
// FUNCTION: STBC 0x004da370 _$E167
// FUNCTION: STBC 0x004da380 _$E166
// FUNCTION: STBC 0x004da390 _$E171
// FUNCTION: STBC 0x004da3a0 _$E170
// FUNCTION: STBC 0x004da3b0 _$E176
// FUNCTION: STBC 0x004da3c0 _$E175
// FUNCTION: STBC 0x004da3d0 _$E188
// FUNCTION: STBC 0x004da3e0 _$E187
// FUNCTION: STBC 0x004da3f0 _$E192
// FUNCTION: STBC 0x004da400 _$E191
// FUNCTION: STBC 0x004da410 _$E196
// FUNCTION: STBC 0x004da420 _$E195
// FUNCTION: STBC 0x004da430 _$E203
// FUNCTION: STBC 0x004da440 _$E202
// FUNCTION: STBC 0x004da450 _$E207
// FUNCTION: STBC 0x004da460 _$E206
// FUNCTION: STBC 0x004da470 _$E213
// FUNCTION: STBC 0x004da480 _$E212
// FUNCTION: STBC 0x004da490 _$E217
// FUNCTION: STBC 0x004da4a0 _$E216
// FUNCTION: STBC 0x004da4b0 _$E221
// FUNCTION: STBC 0x004da4c0 _$E220
// FUNCTION: STBC 0x004da4d0 _$E225
// FUNCTION: STBC 0x004da4e0 _$E224
// FUNCTION: STBC 0x004da4f0 _$E229
// FUNCTION: STBC 0x004da500 _$E228
// FUNCTION: STBC 0x004da510 _$E233
// FUNCTION: STBC 0x004da520 _$E232
// FUNCTION: STBC 0x004da530 _$E237
// FUNCTION: STBC 0x004da540 _$E236
// FUNCTION: STBC 0x004da550 _$E241
// FUNCTION: STBC 0x004da560 _$E240
// FUNCTION: STBC 0x004da570 _$E245
// FUNCTION: STBC 0x004da580 _$E244
// FUNCTION: STBC 0x004da590 _$E249
// FUNCTION: STBC 0x004da5a0 _$E248
// FUNCTION: STBC 0x004da5b0 _$E253
// FUNCTION: STBC 0x004da5c0 _$E252
// FUNCTION: STBC 0x004da600 _$E258
// FUNCTION: STBC 0x004da610 _$E257
// FUNCTION: STBC 0x004da620 _$E262
// FUNCTION: STBC 0x004da630 _$E261
// FUNCTION: STBC 0x004da640 _$E267
// FUNCTION: STBC 0x004da650 _$E266
// FUNCTION: STBC 0x004da660 _$E271
// FUNCTION: STBC 0x004da670 _$E270
// FUNCTION: STBC 0x004da680 _$E275
// FUNCTION: STBC 0x004da690 _$E274
// FUNCTION: STBC 0x004da6a0 _$E279
// FUNCTION: STBC 0x004da6b0 _$E278
// FUNCTION: STBC 0x004da6c0 _$E283
// FUNCTION: STBC 0x004da6d0 _$E282
// FUNCTION: STBC 0x004da6e0 _$E288
// FUNCTION: STBC 0x004da6f0 _$E287
// FUNCTION: STBC 0x004da700 _$E292
// FUNCTION: STBC 0x004da710 _$E291
// FUNCTION: STBC 0x004da720 _$E296
// FUNCTION: STBC 0x004da730 _$E295
// FUNCTION: STBC 0x004da740 _$E300
// FUNCTION: STBC 0x004da750 _$E299
// FUNCTION: STBC 0x004da760 _$E306
// FUNCTION: STBC 0x004da770 _$E305
// FUNCTION: STBC 0x004da780 _$E311
// FUNCTION: STBC 0x004da790 _$E310
// FUNCTION: STBC 0x004da7a0 _$E316
// FUNCTION: STBC 0x004da7b0 _$E315
// FUNCTION: STBC 0x004da7c0 _$E320
// FUNCTION: STBC 0x004da7d0 _$E319
// FUNCTION: STBC 0x004da7e0 _$E325
// FUNCTION: STBC 0x004da7f0 _$E324
// FUNCTION: STBC 0x004da800 _$E329
// FUNCTION: STBC 0x004da810 _$E328
// FUNCTION: STBC 0x004da820 _$E333
// FUNCTION: STBC 0x004da830 _$E332
// FUNCTION: STBC 0x004da840 _$E338
// FUNCTION: STBC 0x004da850 _$E337
// FUNCTION: STBC 0x004da860 _$E342
// FUNCTION: STBC 0x004da870 _$E341
// FUNCTION: STBC 0x004da880 _$E347
// FUNCTION: STBC 0x004da890 _$E346
// FUNCTION: STBC 0x004da8a0 _$E351
// FUNCTION: STBC 0x004da8b0 _$E350
// FUNCTION: STBC 0x004da8c0 _$E355
// FUNCTION: STBC 0x004da8d0 _$E354
// FUNCTION: STBC 0x004da8e0 _$E360
// FUNCTION: STBC 0x004da8f0 _$E359
// FUNCTION: STBC 0x004da900 _$E365
// FUNCTION: STBC 0x004da910 _$E364
// FUNCTION: STBC 0x004da920 _$E369
// FUNCTION: STBC 0x004da930 _$E368
// FUNCTION: STBC 0x004da940 _$E373
// FUNCTION: STBC 0x004da950 _$E372
// FUNCTION: STBC 0x004da960 _$E377
// FUNCTION: STBC 0x004da970 _$E376
// FUNCTION: STBC 0x004da980 _$E381
// FUNCTION: STBC 0x004da990 _$E380
// FUNCTION: STBC 0x004da9a0 _$E385
// FUNCTION: STBC 0x004da9b0 _$E384
// FUNCTION: STBC 0x004da9c0 _$E389
// FUNCTION: STBC 0x004da9d0 _$E388
// FUNCTION: STBC 0x004da9e0 _$E393
// FUNCTION: STBC 0x004da9f0 _$E392
// FUNCTION: STBC 0x004daa00 _$E397
// FUNCTION: STBC 0x004daa10 _$E396
// FUNCTION: STBC 0x004daa20 _$E402
// FUNCTION: STBC 0x004daa30 _$E401
// FUNCTION: STBC 0x004daa40 _$E406
// FUNCTION: STBC 0x004daa50 _$E405
// FUNCTION: STBC 0x004daa60 _$E411
// FUNCTION: STBC 0x004daa70 _$E410
// FUNCTION: STBC 0x004daa80 _$E416
// FUNCTION: STBC 0x004daa90 _$E415
// FUNCTION: STBC 0x004daaa0 _$E422
// FUNCTION: STBC 0x004daab0 _$E421
// FUNCTION: STBC 0x004daac0 _$E427
// FUNCTION: STBC 0x004daad0 _$E426
// FUNCTION: STBC 0x004daae0 _$E431
// FUNCTION: STBC 0x004daaf0 _$E430

// The standard streams' initialisers and exit-time destructors (<iostream>).

// The NiRTTI's dynamic initialiser, the registration of its exit-time destructor and the guarded destructor.
// FUNCTION: STBC 0x004d9780 _$E437
// FUNCTION: STBC 0x004d9790 _$E433
// FUNCTION: STBC 0x004d97b0 _$E436
// FUNCTION: STBC 0x004d97c0 _$E434
// DATA: STBC 0x985AA8 ?rtti@AnimatedTriShapeParticles@@2VNiRTTI@@B
const NiRTTI AnimatedTriShapeParticles::rtti( "AnimatedTriShapeParticles", &NiTriShape::rtti );

/*
================
AnimatedTriShapeParticles::AnimatedTriShapeParticles

Four vertices and two triangles per particle, none of them active yet,
over the caller's arrays.
================
*/
// FUNCTION: STBC 0x004d97e0
AnimatedTriShapeParticles::AnimatedTriShapeParticles( unsigned short particleCount, NiPoint3 *vertices, NiPoint3 *normals, NiColorA *colors, NiPoint2 *textures, unsigned short *triList, NiPoint3 *positions_, float *sizes_, NiColorA *particleColors_, unsigned short *frames_, TextureAnimTrack **tracks_ )
	: NiTriShape( new NiTriShapeDynamicData( particleCount * 4, vertices, normals, colors, textures, particleCount * 2, triList, 0, 0 ) ) {
	positions = positions_;
	sizes = sizes_;
	particleColors = particleColors_;
	frames = frames_;
	tracks = tracks_;
}

/*
================
AnimatedTriShapeParticles::SetActiveParticleCount
================
*/
// FUNCTION: STBC 0x004d98f0
void AnimatedTriShapeParticles::SetActiveParticleCount( unsigned short count ) {
	GetDynamicData()->SetActiveTriangleCount( count * 2 );
	GetDynamicData()->SetActiveVertexCount( count * 4 );
	GetModelBound().needUpdate = true;
}

/*
================
AnimatedTriShapeParticles::GetActiveParticleCount
================
*/
// FUNCTION: STBC 0x004d9930
unsigned short AnimatedTriShapeParticles::GetActiveParticleCount() {
	return ( (NiTriShapeDynamicData *)GetPackedModelData() )->GetActiveTriangleCount() / 2;
}

/*
================
AnimatedTriShapeParticles::UpdateQuads

The camera's axes are brought into model space; each quad is centred half
its size behind its particle, towards the camera, and spans the size along
the camera's up and right axes. Each quad shows its particle's frame of its
track.
================
*/
// FUNCTION: STBC 0x004d9950
void AnimatedTriShapeParticles::UpdateQuads( NiCamera *camera ) {
	// MATCH-PENDING: R17, the particle's track and frame are named in locals before their one use, and the pointer tests are explicit: only the inline budget shows them
	NiTriShapeDynamicData *data = GetDynamicData();
	unsigned short count = GetActiveParticleCount();
	NiPoint3 *vertices = data->GetVertices();
	NiColorA *colors = data->GetColors();
	NiPoint3 up = camera->GetWorldUpVector() * GetWorldRotate();
	NiPoint3 right = camera->GetWorldRightVector() * GetWorldRotate();
	NiPoint3 direction = camera->GetWorldDirection() * GetWorldRotate();
	unsigned short i;
	unsigned short vertex;
	if ( colors != NULL && particleColors != NULL ) {
		vertex = 0;
		for ( i = 0; i < count; i++ ) {
			float halfSize = sizes[i] * 0.5f;
			NiPoint3 upOffset = up * halfSize;
			NiPoint3 rightOffset = right * halfSize;
			NiPoint3 directionOffset = direction * halfSize;
			vertices[vertex] = positions[i];
			vertices[vertex] -= upOffset;
			vertices[vertex] -= rightOffset;
			vertices[vertex] -= directionOffset;
			colors[vertex] = particleColors[i];
			vertex++;
			vertices[vertex] = positions[i];
			vertices[vertex] -= upOffset;
			vertices[vertex] += rightOffset;
			vertices[vertex] -= directionOffset;
			colors[vertex] = particleColors[i];
			vertex++;
			vertices[vertex] = positions[i];
			vertices[vertex] += upOffset;
			vertices[vertex] += rightOffset;
			vertices[vertex] -= directionOffset;
			colors[vertex] = particleColors[i];
			vertex++;
			vertices[vertex] = positions[i];
			vertices[vertex] += upOffset;
			vertices[vertex] -= rightOffset;
			vertices[vertex] -= directionOffset;
			colors[vertex] = particleColors[i];
			vertex++;
		}
	} else {
		vertex = 0;
		for ( i = 0; i < count; i++ ) {
			float halfSize = sizes[i] * 0.5f;
			NiPoint3 upOffset = up * halfSize;
			NiPoint3 rightOffset = right * halfSize;
			NiPoint3 directionOffset = direction * halfSize;
			vertices[vertex] = positions[i];
			vertices[vertex] -= upOffset;
			vertices[vertex] -= rightOffset;
			vertices[vertex] -= directionOffset;
			vertex++;
			vertices[vertex] = positions[i];
			vertices[vertex] -= upOffset;
			vertices[vertex] += rightOffset;
			vertices[vertex] -= directionOffset;
			vertex++;
			vertices[vertex] = positions[i];
			vertices[vertex] += upOffset;
			vertices[vertex] += rightOffset;
			vertices[vertex] -= directionOffset;
			vertex++;
			vertices[vertex] = positions[i];
			vertices[vertex] += upOffset;
			vertices[vertex] -= rightOffset;
			vertices[vertex] -= directionOffset;
			vertex++;
		}
	}
	NiPoint2 *textures = data->GetTextures();
	if ( textures != NULL ) {
		for ( i = 0; i < count; i++ ) {
			TextureAnimTrack *track = tracks[i];
			unsigned short frame = frames[i];
			track->GetFrameCorners( frame, &textures[i * 4] );
		}
	}
	modelData->IncRevisionID();
}

/*
================
AnimatedTriShapeParticles::OnPreDisplay
================
*/
// FUNCTION: STBC 0x004da0c0
void AnimatedTriShapeParticles::OnPreDisplay( NiCamera *camera ) {
	NiGeometry::OnPreDisplay( camera );
	UpdateQuads( camera );
}

/*
================
AnimatedTriShapeParticles::UpdateWorldBound
================
*/
// FUNCTION: STBC 0x004da0e0
void AnimatedTriShapeParticles::UpdateWorldBound() {
	NiBound &modelBound = GetModelBound();
	if ( modelBound.needUpdate ) {
		modelBound.ComputeFromData( GetActiveParticleCount(), GetPositions() );
	}
	worldBound.Update( modelBound, worldRotate, worldTranslate, worldScale );
}
