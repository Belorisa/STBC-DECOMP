// NiPSysController.cpp -- particle emission and motion

#include "NiRTLib.h"
#include <math.h>
#include <stdlib.h>

#include "NiPSysController.h"
#include "NiNode.h"
#include "NiParticles.h"
#include "NiParticlesData.h"
#include "NiMath.h"
#include "NiAutoParticles.h"
#include "NiAutoParticlesData.h"
#include "NiColorData.h"
#include "NiColorKey.h"
#include "NiForce.h"
#include "NiGravity.h"
#include "NiLinColorKey.h"
#include "NiParticleBomb.h"
#include "NiPlanarCollider.h"
#include "NiPosKey.h"
#include "NiSphericalCollider.h"
#include "NiTriShape.h"
#include "NiTriShapeData.h"

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x007b33c0 _$E37
// FUNCTION: STBC 0x007b33d0 _$E36
// FUNCTION: STBC 0x007b33e0 _$E61
// FUNCTION: STBC 0x007b33f0 _$E60
// FUNCTION: STBC 0x007b3400 _$E65
// FUNCTION: STBC 0x007b3410 _$E64
// FUNCTION: STBC 0x007b3420 _$E69
// FUNCTION: STBC 0x007b3430 _$E68
// FUNCTION: STBC 0x007b3440 _$E85
// FUNCTION: STBC 0x007b3450 _$E84
// FUNCTION: STBC 0x007b3460 _$E100
// FUNCTION: STBC 0x007b3470 _$E99
// FUNCTION: STBC 0x007b3800 _$E118
// FUNCTION: STBC 0x007b3810 _$E117
// FUNCTION: STBC 0x007b3940 _$E122
// FUNCTION: STBC 0x007b3950 _$E121
// FUNCTION: STBC 0x007b3960 _$E126
// FUNCTION: STBC 0x007b3970 _$E125
// FUNCTION: STBC 0x007b3980 _$E133
// FUNCTION: STBC 0x007b3990 _$E132
// FUNCTION: STBC 0x007b39a0 _$E137
// FUNCTION: STBC 0x007b39b0 _$E136
// FUNCTION: STBC 0x007b39c0 _$E141
// FUNCTION: STBC 0x007b39d0 _$E140
// FUNCTION: STBC 0x007b3a60 _$E105
// FUNCTION: STBC 0x007b3a70 _$E104
// FUNCTION: STBC 0x007b3a80 _$E109
// FUNCTION: STBC 0x007b3a90 _$E108
// FUNCTION: STBC 0x007b3aa0 _$E49
// FUNCTION: STBC 0x007b3ab0 _$E48
// FUNCTION: STBC 0x007b3ac0 _$E53
// FUNCTION: STBC 0x007b3ad0 _$E52
// FUNCTION: STBC 0x007b3b80 _$E81
// FUNCTION: STBC 0x007b3b90 _$E80
// FUNCTION: STBC 0x007b3bd0 _$E57
// FUNCTION: STBC 0x007b3be0 _$E56

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x007b39e0 _$E145
// FUNCTION: STBC 0x007b39f0 _$E144
// FUNCTION: STBC 0x007b3a00 _$E149
// FUNCTION: STBC 0x007b3a10 _$E148
// FUNCTION: STBC 0x007b3a20 _$E186
// FUNCTION: STBC 0x007b3a30 _$E185
// FUNCTION: STBC 0x007b3a40 _$E192
// FUNCTION: STBC 0x007b3a50 _$E191
// FUNCTION: STBC 0x007b3bf0 _$E153
// FUNCTION: STBC 0x007b3c00 _$E152
// FUNCTION: STBC 0x007b3c10 _$E160
// FUNCTION: STBC 0x007b3c20 _$E159
// FUNCTION: STBC 0x007b3c30 _$E182
// FUNCTION: STBC 0x007b3c40 _$E181
// FUNCTION: STBC 0x007b3c50 _$E164
// FUNCTION: STBC 0x007b3c60 _$E163
// FUNCTION: STBC 0x007b3c70 _$E178
// FUNCTION: STBC 0x007b3c80 _$E177
// FUNCTION: STBC 0x007b3c90 _$E156
// FUNCTION: STBC 0x007b3ca0 _$E155

// The <iostream> quads (ios_base::Init, _Winit) and the locale-id pair.
// FUNCTION: STBC 0x007b3820 _$E212
// FUNCTION: STBC 0x007b3840 _$E211
// FUNCTION: STBC 0x007b3240 _$E17
// FUNCTION: STBC 0x007b3250 _$E14
// FUNCTION: STBC 0x007b3260 _$E16
// FUNCTION: STBC 0x007b3270 _$E15
// FUNCTION: STBC 0x007b3280 _$E23
// FUNCTION: STBC 0x007b3290 _$E20
// FUNCTION: STBC 0x007b32a0 _$E22
// FUNCTION: STBC 0x007b32b0 _$E21

// FUNCTION: STBC 0x007ae970 _$E198
// FUNCTION: STBC 0x007ae980 _$E194
// FUNCTION: STBC 0x007ae9a0 _$E197
// FUNCTION: STBC 0x007ae9b0 _$E195
// DATA: STBC 0x9A0770 ?rtti@NiParticleSystemController@@2VNiRTTI@@B
const NiRTTI NiParticleSystemController::rtti( "NiParticleSystemController", &NiTimeController::rtti );

// DATA: STBC 0x89878C ?epsilon@NiParticleSystemController@@1MB
const float NiParticleSystemController::epsilon = 0.0001f;

/*
================
NiParticleSystemController::RegisterLoader
================
*/
// FUNCTION: STBC 0x7AE9D0 ?RegisterLoader@NiParticleSystemController@@SAHXZ
NiImplementRegister( NiParticleSystemController )

/*
================
NiParticleSystemController::GetController
================
*/
// FUNCTION: STBC 0x7AEB20
NiParticleSystemController *NiParticleSystemController::GetController( NiObjectNET *target ) {
	for ( NiTimeController *controller = target->GetControllers(); controller; controller = controller->GetNext() ) {
		NiParticleSystemController *particleController = NiDynamicCast( NiParticleSystemController, controller );
		if ( particleController ) {
			return particleController;
		}
	}
	return 0;
}

/*
================
NiParticleSystemController::NiParticleSystemController

No particles and no arrays yet; the particles are emitted about -z.
================
*/
// FUNCTION: STBC 0x7AEB70
NiParticleSystemController::NiParticleSystemController( NiColorData *colorData_ ) :
	initialNormal( -NiPoint3::UNIT_Z ),
	initialNormalU( NiPoint3::UNIT_X ),
	initialNormalV( NiPoint3::UNIT_Y ),
	rotationAxis( NiPoint3::UNIT_X ),
	colorData( colorData_ ) {
	speed = 1.0f;
	speedRandom = 0.0f;
	emitterHeight = 1.0f;
	emitterWidth = 1.0f;
	emitterDepth = 0.0f;
	lifeSpan = 0.0f;
	lifeSpanVar = 0.0f;
	normalJitter = 0.0f;
	unknown54 = 0;
	birthRate = 1.0f;
	initialSize = 1.0f;
	unknown58 = 0;
	lastTime = -1.0f;
	velocities = 0;
	forces = 0;
	ages = 0;
	emitRemainder = 0.0f;
	SetUnknown10( false );
	SetUnknown20( true );
	colliders = 0;
	SetUnknownC0( 1 );
	numGenerations = 0;
	SetUnknown700( 0 );
	generations = 0;
	maxNumParticles = 0;
	numParticles = 0;
	positions = 0;
	particleNodes = 0;
	numParticleObjects = 0;
	particleObject = 0;
	particleObjects = 0;
	useRotationAxis = 0;
	unknown108 = 0.0f;
	rotationPeriod = 0.0f;
	rotationPeriodVar = 0.0f;
	rotations = 0;
	rotationSpeeds = 0;
	runUpTime = 0.0f;
	emitStop = -1.0f;
	particleReset = 0;
	numSavedParticles = 0;
	dirDeclinationVar = 0.0f;
	dirDeclination = 0.0f;
	dirPlanarAngleVar = 0.0f;
	dirPlanarAngle = 0.0f;
	lastColorIndex = 0;
	growTime = 0.0f;
	fadeTime = 0.0f;
	srand( 13 );
	particles = 0;
	node2 = 0;
}

/*
================
NiParticleSystemController::~NiParticleSystemController
================
*/
// FUNCTION: STBC 0x7AED80
NiParticleSystemController::~NiParticleSystemController() {
	delete [] velocities;
	delete [] rotations;
	delete [] rotationSpeeds;
	delete [] ages;
	delete [] generations;
	delete [] positions;

	unsigned int i;
	if ( particleReset ) {
		for ( i = 0; i < numSavedParticles; i++ ) {
			particleReset[i].object = 0;
		}
		delete [] particleReset;
	}

	if ( numParticleObjects ) {
		for ( i = 0; i < numParticleObjects; i++ ) {
			particleObjects[i] = 0;
		}
		delete [] particleObjects;
	}
	particleObject = 0;

	if ( particleNodes ) {
		for ( i = 0; i < numParticles; i++ ) {
			particleNodes[i] = 0;
		}
		delete [] particleNodes;
	}

	NiForce *force = forces;
	while ( force ) {
		NiForce *next = force->GetNext();
		delete force;
		force = next;
	}
	NiForce *collider = colliders;
	while ( collider ) {
		NiForce *next = collider->GetNext();
		delete collider;
		collider = next;
	}

	colorData = 0;
}

/*
================
NiParticleSystemController::SetInitialNormal

The first perpendicular drops the normal's smaller components; the second
is the cross product of the two.
================
*/
// FUNCTION: STBC 0x7AF0D0
void NiParticleSystemController::SetInitialNormal( const NiPoint3 &normal ) {
	initialNormal = normal;
	initialNormal.Unitize();

	if ( NiAbs( normal.x ) >= NiAbs( normal.y ) && NiAbs( normal.x ) >= NiAbs( normal.z ) ) {
		initialNormalU.x = normal.y;
		initialNormalU.y = -normal.x;
		initialNormalU.z = 0.0f;
	} else {
		initialNormalU.x = 0.0f;
		initialNormalU.y = -normal.z;
		initialNormalU.z = normal.y;
	}
	initialNormalU.Unitize();

	initialNormalV = initialNormal.Cross( initialNormalU );
}

/*
================
NiParticleSystemController::GetParticleObjectAt
================
*/
// FUNCTION: STBC 0x7AF270
NiAVObject *NiParticleSystemController::GetParticleObjectAt( unsigned int index ) {
	if ( index < numParticleObjects ) {
		return particleObjects[index];
	}
	return 0;
}

/*
================
NiParticleSystemController::SetParticleObjectAt
================
*/
// FUNCTION: STBC 0x7AF290
void NiParticleSystemController::SetParticleObjectAt( NiAVObject *object, unsigned int index ) {
	if ( index < numParticleObjects ) {
		if ( particleObjects[index] ) {
			particleObjects[index] = 0;
		}
		particleObjects[index] = (NiNode *)object;
	}
}

/*
================
NiParticleSystemController::SetNumParticleObjects
================
*/
// FUNCTION: STBC 0x7AF310
void NiParticleSystemController::SetNumParticleObjects( unsigned int count ) {
	unsigned int i;
	if ( numParticleObjects ) {
		for ( i = 0; i < numParticleObjects; i++ ) {
			particleObjects[i] = 0;
		}
		delete [] particleObjects;
		particleObjects = 0;
	}

	numParticleObjects = count;
	if ( numParticleObjects > 0 ) {
		particleObjects = new NiPointer<NiNode>[numParticleObjects];
		for ( i = 0; i < numParticleObjects; i++ ) {
			particleObjects[i] = 0;
		}
	}
}

/*
================
NiParticleSystemController::InitializeTarget
================
*/
// FUNCTION: STBC 0x7AF450
void NiParticleSystemController::InitializeTarget() {
	particles = 0;
	node2 = 0;
	// AnimOnly.exe 0x49E523 (NiPSysController.cpp)
	if ( target ) {
		if ( NiIsKindOf( NiParticles, target ) ) {
			NiParticles *particles_ = (NiParticles *)target;
			SetMaxNumParticles( particles_->GetVertexCount() );
			particles_->SetActiveParticleCount( numParticles );
			particles_->GetModelBound().SetNeedUpdate( true );
			particles = particles_;
		} else if ( NiIsKindOf( NiNode, target ) ) {
			node2 = (NiNode *)target;
		} else {
			assert( false );
		}
	}
}

/*
================
NiParticleSystemController::PostLinkObject
================
*/
// FUNCTION: STBC 0x7AF500
void NiParticleSystemController::PostLinkObject() {
	InitializeTarget();
}

/*
================
NiParticleSystemController::SetTarget
================
*/
// FUNCTION: STBC 0x7AF510
void NiParticleSystemController::SetTarget( NiObjectNET *target_ ) {
	NiTimeController::SetTarget( target_ );
	InitializeTarget();
}

/*
================
NiParticleSystemController::SetMaxNumParticles
================
*/
// FUNCTION: STBC 0x7AF530
void NiParticleSystemController::SetMaxNumParticles( unsigned int count ) {
	delete [] velocities;
	delete [] rotations;
	delete [] rotationSpeeds;
	delete [] ages;
	delete [] generations;
	delete [] positions;

	unsigned int i;
	if ( particleNodes ) {
		for ( i = 0; i < numParticles; i++ ) {
			particleNodes[i] = 0;
		}
		delete [] particleNodes;
		particleNodes = 0;
	}

	maxNumParticles = count;
	numParticles = 0;
	velocities = new NiPoint3[count];
	rotations = new Rotation[count];
	rotationSpeeds = new float[count];
	ages = new float[count];
	generations = new int[count];
	positions = new NiPoint3[count];
	particleNodes = new NiPointer<NiNode>[count];
	for ( i = 0; i < count; i++ ) {
		particleNodes[i] = 0;
	}

	if ( particleReset ) {
		for ( i = 0; i < numSavedParticles; i++ ) {
			particleReset[i].object = 0;
		}
		delete [] particleReset;
		particleReset = 0;
	}
	numSavedParticles = 0;
}

/*
================
NiParticleSystemController::SetParticleObject

Drops the particles' nodes along with the old object.
================
*/
// FUNCTION: STBC 0x7AF7D0
void NiParticleSystemController::SetParticleObject( NiNode *object ) {
	particleObject = 0;
	if ( particleNodes ) {
		for ( unsigned int i = 0; i < numParticles; i++ ) {
			particleNodes[i] = 0;
		}
	}
	particleObject = object;
	numParticles = 0;
}

/*
================
NiParticleSystemController::AddSavedParticle
================
*/
// FUNCTION: STBC 0x7AF870
void NiParticleSystemController::AddSavedParticle( const Particle &particle ) {
	if ( !particleReset ) {
		particleReset = new Particle[maxNumParticles];
		numSavedParticles = 0;
	}
	particleReset[numSavedParticles++] = particle;
}

/*
================
NiParticleSystemController::AddParticle

Emits a saved particle: its direction scaled by a speed drawn about the
emission speed.
================
*/
// FUNCTION: STBC 0x7AF9C0
void NiParticleSystemController::AddParticle( const Particle &particle ) {
	if ( numParticles >= maxNumParticles ) {
		return;
	}

	float speedDelta = rand() * speedRandom * ( 1.0f / RAND_MAX ) - speedRandom * 0.5f;
	NiPoint3 *vertices = particles ? particles->modelData->vertex : positions;
	vertices[numParticles] = particle.position;
	velocities[numParticles] = ( speedDelta + speed ) * particle.direction;
	rotations[numParticles] = particle.rotation;
	rotationSpeeds[numParticles] = particle.rotationSpeed;
	ages[numParticles] = 0.0f;
	generations[numParticles] = 0;

	if ( particleObject || particle.object ) {
		NiNode *particleNode = new NiNode;
		if ( particle.object ) {
			particleNode->AttachChild( particle.object, true );
		} else {
			particleNode->AttachChild( (NiAVObject *)particleObject->Clone(), true );
		}
		particleNode->SetTranslate( vertices[numParticles] );
		particleNodes[numParticles] = particleNode;
		node2->AttachChild( particleNode, true );
		particleNode->UpdateProperties();
		particleNode->UpdateEffects();
	}

	numParticles++;
	if ( particles ) {
		NiParticlesData *data = (NiParticlesData *)(NiGeometryData *)particles->modelData;
		if ( (unsigned short)numParticles <= data->vertexCount ) {
			data->activeVertexCount = (unsigned short)numParticles;
		} else {
			data->activeVertexCount = data->vertexCount;
		}
	}
	if ( particles ) {
		particles->modelData->bound.needUpdate = true;
	}
}

/*
================
NiParticleSystemController::AddForce
================
*/
// FUNCTION: STBC 0x7AFBF0
void NiParticleSystemController::AddForce( NiForce *force ) {
	force->SetNext( forces );
	forces = force;
}

/*
================
NiParticleSystemController::AddCollider
================
*/
// FUNCTION: STBC 0x7AFC10
void NiParticleSystemController::AddCollider( NiForce *collider ) {
	collider->SetNext( colliders );
	colliders = collider;
}

/*
================
NiParticleSystemController::RemoveParticle
================
*/
// FUNCTION: STBC 0x7AFC30
void NiParticleSystemController::RemoveParticle( unsigned int index ) {
	NiPoint3 *vertices = particles ? particles->modelData->vertex : positions;
	unsigned int last = numParticles - 1;
	ages[index] = ages[last];
	generations[index] = generations[last];
	vertices[index] = vertices[last];
	if ( particleNodes[index] ) {
		node2->DetachChild( particleNodes[index] );
		particleNodes[index] = 0;
		particleNodes[index] = particleNodes[last];
		particleNodes[last] = 0;
	}
	velocities[index] = velocities[last];
	rotations[index] = rotations[last];
	rotationSpeeds[index] = rotationSpeeds[last];
	numParticles = last;
}

/*
================
NiParticleSystemController::SpawnParticle

A particle of the next generation, born where its parent is.
================
*/
// FUNCTION: STBC 0x7AFE10
void NiParticleSystemController::SpawnParticle( const Particle &parent ) {
	if ( parent.generation >= numGenerations ) {
		return;
	}

	NiPoint3 *vertices;
	NiColorA *colors;
	float *sizes;
	// AnimOnly.exe 0x49F0BC (NiPSysController.cpp) reads the arrays through the
	// particles' accessors
	if ( particles ) {
		vertices = particles->GetVertices();
		colors = particles->GetColors();
		sizes = particles->GetSizes();
	} else {
		vertices = positions;
		colors = 0;
		sizes = 0;
	}

	ages[numParticles] = parent.age - lifeSpan;
	generations[numParticles] = parent.generation + 1;
	vertices[numParticles] = parent.position;
	velocities[numParticles] = parent.direction;
	rotations[numParticles] = parent.rotation;
	rotationSpeeds[numParticles] = parent.rotationSpeed;

	if ( particleObject ) {
		NiNode *particleNode = new NiNode;
		if ( numParticleObjects ) {
			unsigned int index = generations[numParticles] - 1;
			if ( index >= numParticleObjects ) {
				index = numParticleObjects - 1;
			}
			particleNode->AttachChild( (NiAVObject *)particleObjects[index]->Clone(), true );
		} else {
			particleNode->AttachChild( (NiAVObject *)particleObject->Clone(), true );
		}
		particleNode->SetTranslate( vertices[numParticles] );
		NiMatrix3 rotate;
		rotate.MakeRotation( rotations[numParticles].angle, rotations[numParticles].axis.x, rotations[numParticles].axis.y,
			rotations[numParticles].axis.z );
		particleNode->SetRotate( rotate );
		particleNodes[numParticles] = particleNode;
		node2->AttachChild( particleNode, true );
		particleNode->UpdateProperties();
		particleNode->UpdateEffects();
	}

	if ( colors && GetNumKeys() ) {
		colors[numParticles] = GetColor( ages[numParticles] );
	}

	if ( growTime != 0.0f || fadeTime != 0.0f ) {
		float growFade = GetGrowFade( ages[numParticles], generations[numParticles] );
		if ( sizes ) {
			sizes[numParticles] = growFade;
		} else if ( particleNodes[numParticles] ) {
			if ( growFade > 0.0f ) {
				particleNodes[numParticles]->SetScale( growFade );
			} else {
				particleNodes[numParticles]->SetScale( -growFade );
			}
		}
	}

	numParticles++;
	if ( particles ) {
		NiParticlesData *data = (NiParticlesData *)(NiGeometryData *)particles->modelData;
		if ( (unsigned short)numParticles <= data->vertexCount ) {
			data->activeVertexCount = (unsigned short)numParticles;
		} else {
			data->activeVertexCount = data->vertexCount;
		}
	}
}

/*
================
NiParticleSystemController::GetGrowFade
================
*/
// FUNCTION: STBC 0x7B0140
float NiParticleSystemController::GetGrowFade( float age, int generation ) {
	if ( generation == 0 && growTime != 0.0f && age <= growTime ) {
		if ( age < 0.0f ) {
			age = 0.0f;
		}
		return age / growTime;
	}

	if ( generation >= numGenerations && fadeTime != 0.0f ) {
		float fadeStart = lifeSpan - fadeTime;
		if ( age > fadeStart ) {
			if ( age > lifeSpan ) {
				age = lifeSpan;
			}
			return 1.0f - ( age - fadeStart ) / fadeTime;
		}
	}
	return 1.0f;
}

/*
================
NiParticleSystemController::GetColor
================
*/
// FUNCTION: STBC 0x7B0200
NiColorA NiParticleSystemController::GetColor( float age ) {
	unsigned int numKeys;
	NiColorKey::KeyType keyType;
	NiColorKey **keys = GetAnim( numKeys, keyType );
	NiColorA keyColor = NiColorKey::GenInterp( age / lifeSpan, keys, keyType, numKeys, lastColorIndex );

	if ( keyColor.r < 0.0f ) {
		keyColor.r = 0.0f;
	} else if ( keyColor.r > 1.0f ) {
		keyColor.r = 1.0f;
	}
	if ( keyColor.g < 0.0f ) {
		keyColor.g = 0.0f;
	} else if ( keyColor.g > 1.0f ) {
		keyColor.g = 1.0f;
	}
	if ( keyColor.b < 0.0f ) {
		keyColor.b = 0.0f;
	} else if ( keyColor.b > 1.0f ) {
		keyColor.b = 1.0f;
	}
	if ( keyColor.a < 0.0f ) {
		keyColor.a = 0.0f;
	} else if ( keyColor.a > 1.0f ) {
		keyColor.a = 1.0f;
	}
	return keyColor;
}

/*
================
NiParticleSystemController::UpdateParticles

One step of the system up to time. When the system moves with its target,
the forces' frames and the particles follow the target's motion since the
last step. Particles past the system's lifetime are retired (and may
spawn), the others are rotated, collided, moved by the forces and
recolored and resized. Then the particles born during the step are
emitted, each one aged by the part of the step it has lived.
================
*/
// FUNCTION: STBC 0x7B0330
// PARKED: schedule: the spread-3 speed scaling of x and z is grouped ( random term * speed ) before the velocity, retail's order (stock 3.1, tms, multiplies the velocity first: Totally Games regrouped it); y in the stock text already sorts speed first here; the x statement's two op162 tuples put the 81-tuple region cut after z's lea ecx (retail's cut is one tuple later: mov edx, [esi+0xbc] joins z's fild), so z's address loads come after NiSymmetricRandom's subtraction; no spelling keeps x's order with one tuple fewer; the body follows AnimOnly's debug copy 0x49F6FF statement for statement
void NiParticleSystemController::UpdateParticles( float time ) {
	float scale;
	NiPoint3 translate;
	NiMatrix3 rotate;
	if ( GetUnknown20() ) {
		if ( particles )
			GetWorldTransform( particles, scale, translate, rotate );
		else
			GetWorldTransform( node2, scale, translate, rotate );
	}

	// the target's motion since the last step, in its old frame
	NiMatrix3 deltaRotate;
	NiPoint3 deltaTranslate;
	float deltaScale;
	if ( GetUnknown20() ) {
		deltaRotate = rotate.TransposeTimes( worldRotate );
		deltaTranslate = ( worldTranslate - translate ) * rotate;
		if ( scale < 0.0001f ) {
			deltaScale = 0.0f;
			deltaTranslate *= 0.0f;
		} else {
			deltaScale = worldScale / scale;
			deltaTranslate /= scale;
		}
		worldRotate = rotate;
		worldTranslate = translate;
		worldScale = scale;
	}

	NiPoint3 *vertices;
	NiColorA *colors;
	float *sizes;
	if ( particles ) {
		vertices = particles->GetVertices();
		colors = particles->GetColors();
		sizes = particles->GetSizes();
	} else {
		vertices = positions;
		colors = 0;
		sizes = 0;
	}

	NiForce *force;
	if ( GetUnknown20() ) {
		for ( force = colliders; force; force = force->GetNext() )
			force->UpdateWorld( deltaRotate, deltaTranslate, deltaScale );
		for ( force = forces; force; force = force->GetNext() )
			force->UpdateWorld( deltaRotate, deltaTranslate, deltaScale );
	}

	float deltaTime = time - lastTime;

	// retire the particles that outlive the system's lifetime
	unsigned int i;
	for ( i = 0; i < numParticles; i++ ) {
		if ( deltaTime + ages[i] > lifeSpan ) {
			Particle particle;
			particle.position = vertices[i];
			particle.direction = velocities[i];
			particle.rotation = rotations[i];
			particle.rotationSpeed = rotationSpeeds[i];
			particle.age = ages[i];
			particle.generation = generations[i];
			RemoveParticle( i );
			i--;
			if ( GetUnknown700() == 3 )
				SpawnParticle( particle );
		}
	}

	// move the others
	for ( i = 0; i < numParticles; i++ ) {
		if ( GetUnknown20() ) {
			vertices[i] = deltaRotate * deltaScale * vertices[i] + deltaTranslate;
			velocities[i] = deltaRotate * deltaScale * velocities[i];
		}

		// the collider hit last along the step wins
		bool hit = false;
		float hitTime = -1.0f;
		NiPoint3 hitPosition;
		NiPoint3 hitVelocity;
		float hitStep;
		for ( force = colliders; force; force = force->GetNext() ) {
			float stepTime = deltaTime;
			NiPoint3 position = vertices[i];
			NiPoint3 velocity = velocities[i];
			if ( force->Apply( position, velocity, stepTime, time ) ) {
				hit = true;
				assert( stepTime >= 0.0f );
				if ( stepTime > hitTime ) {
					hitPosition = position;
					hitVelocity = velocity;
					hitStep = stepTime;
					hitTime = stepTime;
				}
			}
		}
		if ( hit ) {
			vertices[i] = hitPosition;
			velocities[i] = hitVelocity;
			vertices[i] += hitStep * velocities[i];
		}

		if ( particleNodes[i] ) {
			NiMatrix3 particleRotate;
			particleRotate.MakeRotation( rotations[i].angle, rotations[i].axis.x, rotations[i].axis.y, rotations[i].axis.z );
			particleNodes[i]->SetRotate( particleRotate );
		}
		rotations[i].angle += deltaTime * rotationSpeeds[i];
		if ( rotations[i].angle > NI_TWO_PI )
			rotations[i].angle -= NI_TWO_PI;

		// a collision that kills the particle, or splits it
		int onCollide = GetUnknown700();
		if ( !hit )
			vertices[i] += deltaTime * velocities[i];
		else if ( onCollide == 1 || onCollide == 2 ) {
			Particle particle;
			particle.position = vertices[i];
			particle.direction = velocities[i];
			particle.rotation = rotations[i];
			particle.rotationSpeed = rotationSpeeds[i];
			particle.age = ages[i];
			particle.generation = generations[i];
			RemoveParticle( i );
			i--;
			if ( onCollide == 2 )
				SpawnParticle( particle );
			continue;
		}

		for ( force = forces; force; force = force->GetNext() )
			force->Apply( vertices[i], velocities[i], deltaTime, time );
		if ( particleNodes[i] )
			particleNodes[i]->SetTranslate( vertices[i] );
		ages[i] += deltaTime;

		if ( colors && GetNumKeys() )
			colors[i] = GetColor( ages[i] );
		if ( growTime != 0.0f || fadeTime != 0.0f ) {
			float growFade = GetGrowFade( ages[i], generations[i] );
			if ( sizes )
				sizes[i] = growFade;
			else if ( particleNodes[i] ) {
				if ( growFade > 0.0f )
					particleNodes[i]->SetScale( growFade );
				else
					particleNodes[i]->SetScale( -growFade );
			}
		}
	}

	// how many particles are born during the step; the fraction carries
	// over to the next step
	unsigned int numNew;
	if ( emitStop != -1.0f && time > emitStop ) {
		numNew = 0;
		emitRemainder = 0.0f;
	} else {
		float birth;
		if ( GetUnknown10() )
			birth = maxNumParticles * ( deltaTime / lifeSpan ) + emitRemainder;
		else
			birth = deltaTime * birthRate + emitRemainder;
		unsigned int room = maxNumParticles - numParticles;
		numNew = (unsigned int)birth;
		emitRemainder = birth - numNew;
		if ( numNew > room ) {
			numNew = room;
			emitRemainder = 0.0f;
		}
	}

	for ( i = 0; i < numNew; i++ ) {
		float ageOffset = NiUnitRandom() * deltaTime;
		float speedDelta = NiUnitRandom() * speedRandom - 0.5f * speedRandom;
		ages[numParticles + i] = deltaTime - ageOffset;
		float age = ages[numParticles + i];
		generations[numParticles + i] = 0;

		int emitType = GetUnknownC0();
		if ( emitType == 0 ) {
			velocities[numParticles + i].x = NiUnitRandom() * speedRandom - 0.5f * speedRandom;
			velocities[numParticles + i].y = NiUnitRandom() * speedRandom - 0.5f * speedRandom;
			velocities[numParticles + i].z = -speed - NiUnitRandom() * speedRandom + 0.5f * speedRandom;
		} else if ( emitType == 1 ) {
			int spread = GetUnknown7800();
			if ( spread == 3 ) {
				float declination = NiSymmetricRandom() * dirDeclinationVar + dirDeclination;
				float planarAngle = NiSymmetricRandom() * dirPlanarAngleVar + dirPlanarAngle;
				float sinDeclination = NiSin( declination );
				velocities[numParticles + i].x = NiSin( planarAngle ) * sinDeclination;
				velocities[numParticles + i].y = NiCos( planarAngle ) * sinDeclination;
				velocities[numParticles + i].z = NiCos( declination );
				// BUG: redundant: spread is 3 here, so the uniform branch never runs;
				// release drops it, AnimOnly's debug copy keeps the test (0x4A0668)
				if ( spread == 0 ) {
					velocities[numParticles + i].x *= ( NiUnitRandom() * speedDelta + 1.0f ) * speed;
					velocities[numParticles + i].y *= ( NiUnitRandom() * speedDelta + 1.0f ) * speed;
					velocities[numParticles + i].z *= ( NiUnitRandom() * speedDelta + 1.0f ) * speed;
				} else {
					velocities[numParticles + i].x *= ( ( NiSymmetricRandom() * speedDelta + 1.0f ) * speed );
					velocities[numParticles + i].y *= ( NiSymmetricRandom() * speedDelta + 1.0f ) * speed;
					velocities[numParticles + i].z *= ( ( NiSymmetricRandom() * speedDelta + 1.0f ) * speed );
				}
			} else {
				float u, v;
				if ( normalJitter != 0.0f ) {
					u = 0.05f - NiUnitRandom() * 0.1f;
					v = 0.05f - NiUnitRandom() * 0.1f;
				} else {
					u = 0.0f;
					v = 0.0f;
				}
				velocities[numParticles + i] = initialNormal + u * initialNormalU + v * initialNormalV;
				float speedScale = ( speedDelta + speed ) / velocities[numParticles + i].Length();
				velocities[numParticles + i] *= speedScale;
			}
		} else {
			velocities[numParticles + i].x = 0.5f - NiUnitRandom();
			velocities[numParticles + i].y = 0.5f - NiUnitRandom();
			velocities[numParticles + i].z = 0.5f - NiUnitRandom();
			float speedScale = ( speedDelta + speed ) / velocities[numParticles + i].Length();
			velocities[numParticles + i] *= speedScale;
		}

		if ( useRotationAxis )
			rotations[numParticles + i].axis = rotationAxis;
		else {
			rotations[numParticles + i].axis.x = NiSymmetricRandom();
			rotations[numParticles + i].axis.y = NiSymmetricRandom();
			rotations[numParticles + i].axis.z = NiSymmetricRandom();
			rotations[numParticles + i].axis.Unitize();
		}
		if ( GetUnknown7800() == 1 )
			rotations[numParticles + i].angle = NiUnitRandom() * NI_TWO_PI;
		else
			rotations[numParticles + i].angle = 0.0f;
		float period = ( NiUnitRandom() * rotationPeriodVar + 1.0f ) * rotationPeriod;
		if ( NiAbs( period ) >= epsilon )
			rotationSpeeds[numParticles + i] = NI_TWO_PI / period;
		else
			rotationSpeeds[numParticles + i] = 0.0f;

		vertices[numParticles + i].x = NiUnitRandom() * emitterWidth - 0.5f * emitterWidth;
		vertices[numParticles + i].y = NiUnitRandom() * emitterHeight - 0.5f * emitterHeight;
		vertices[numParticles + i].z = 0.0f;

		bool hit = false;
		float hitTime = 0.0f;
		NiPoint3 hitPosition;
		NiPoint3 hitVelocity;
		float hitStep;
		for ( force = colliders; force; force = force->GetNext() ) {
			float stepTime = age;
			NiPoint3 position = vertices[numParticles + i];
			NiPoint3 velocity = velocities[numParticles + i];
			if ( force->Apply( position, velocity, stepTime, time ) ) {
				hit = true;
				if ( stepTime > hitTime ) {
					hitPosition = position;
					hitVelocity = velocity;
					hitStep = stepTime;
					hitTime = stepTime;
				}
			}
		}
		if ( hit ) {
			vertices[numParticles + i] = hitPosition;
			velocities[numParticles + i] = hitVelocity;
			vertices[numParticles + i] += hitStep * velocities[numParticles + i];
		}

		// a collision that kills the new particle, or splits it, takes it
		// out of the count
		int onCollide = GetUnknown700();
		if ( !hit )
			vertices[numParticles + i] += age * velocities[numParticles + i];
		else if ( onCollide == 1 || onCollide == 2 ) {
			Particle particle;
			particle.position = vertices[numParticles + i];
			particle.direction = velocities[numParticles + i];
			particle.rotation = rotations[numParticles + i];
			particle.rotationSpeed = rotationSpeeds[numParticles + i];
			particle.age = ages[numParticles + i];
			particle.generation = generations[numParticles + i];
			i--;
			numNew--;
			if ( onCollide == 2 )
				SpawnParticle( particle );
			continue;
		}

		for ( force = forces; force; force = force->GetNext() )
			force->Apply( vertices[numParticles + i], velocities[numParticles + i], age, time );

		if ( particleObject ) {
			NiNode *particleNode = new NiNode;
			particleNode->AttachChild( (NiAVObject *)particleObject->Clone(), true );
			particleNode->SetTranslate( vertices[numParticles + i] );
			particleNodes[numParticles + i] = particleNode;
			node2->AttachChild( particleNode, true );
			particleNode->UpdateProperties();
			particleNode->UpdateEffects();
		}

		if ( colors && GetNumKeys() )
			colors[numParticles + i] = GetColor( ages[numParticles + i] );
		if ( growTime != 0.0f || fadeTime != 0.0f ) {
			float growFade = GetGrowFade( ages[numParticles + i], generations[numParticles + i] );
			if ( sizes )
				sizes[numParticles + i] = growFade;
			else if ( particleNodes[numParticles + i] ) {
				if ( growFade > 0.0f )
					particleNodes[numParticles + i]->SetScale( growFade );
				else
					particleNodes[numParticles + i]->SetScale( -growFade );
			}
		}
	}

	numParticles += numNew;
	if ( particles )
		particles->SetActiveParticleCount( (unsigned short)numParticles );
	if ( particles ) {
		particles->SetRadius( 0.5f * initialSize );
		particles->GetModelBound().SetNeedUpdate( true );
	}
}

/*
================
NiParticleSystemController::ResetParticles

Emits the saved particles, resets the forces' frames, then runs the
emission over the time before the start, five steps a second.
================
*/
// FUNCTION: STBC 0x7B19A0
void NiParticleSystemController::ResetParticles() {
	unsigned int i;
	for ( i = 0; i < numSavedParticles; i++ ) {
		AddParticle( particleReset[i] );
	}

	NiForce *collider;
	for ( collider = colliders; collider; collider = collider->GetNext() ) {
		collider->UpdateWorldIdentity();
	}
	NiForce *force;
	for ( force = forces; force; force = force->GetNext() ) {
		force->UpdateWorldIdentity();
	}

	if ( runUpTime > 0.0f ) {
		int steps = (int)( runUpTime * 5.0f );
		if ( steps < 1 ) {
			steps = 1;
		}
		float step = runUpTime / steps;
		float saveLastTime = lastTime;
		lastTime = loKeyTime - runUpTime;
		for ( int j = 0; j < steps; j++ ) {
			UpdateParticles( step + lastTime );
			lastTime = step + lastTime;
		}
		lastTime = saveLastTime;
	}
}

/*
================
NiParticleSystemController::GetWorldTransform
================
*/
// FUNCTION: STBC 0x7B1AB0
void NiParticleSystemController::GetWorldTransform( NiAVObject *object, float &scale, NiPoint3 &translate, NiMatrix3 &rotate ) {
	NiNode *parent = object->GetParent();
	if ( parent ) {
		scale = object->GetScale() * parent->GetWorldScale();
		rotate = parent->GetWorldRotate() * object->GetRotate();
		float parentScale = parent->GetWorldScale();
		translate = parentScale * ( parent->GetWorldRotate() * object->GetTranslate() ) + parent->GetWorldTranslate();
	} else {
		scale = object->GetScale();
		rotate = object->GetRotate();
		translate = object->GetTranslate();
	}
}

/*
================
NiParticleSystemController::Update

Running backwards restarts the system; the first update after a stop
restarts it without emitting.
================
*/
// FUNCTION: STBC 0x7B1B90
void NiParticleSystemController::Update( float time ) {
	if ( DontDoUpdate( time ) ) {
		return;
	}

	float scaledTime = ComputeScaledTime( time );
	if ( lastTime > 0.0f && time != 0.0f ) {
		if ( fabsf( scaledTime - lastTime ) < epsilon ) {
			return;
		}
		if ( scaledTime < lastTime ) {
			while ( numParticles ) {
				RemoveParticle( numParticles - 1 );
			}
			lastTime = loKeyTime;
			if ( particles ) {
				GetWorldTransform( particles, worldScale, worldTranslate, worldRotate );
			} else {
				GetWorldTransform( node2, worldScale, worldTranslate, worldRotate );
			}
			ResetParticles();
		}
		UpdateParticles( scaledTime );
		lastTime = scaledTime;
	} else {
		lastTime = scaledTime;
		if ( particles ) {
			GetWorldTransform( particles, worldScale, worldTranslate, worldRotate );
		} else {
			GetWorldTransform( node2, worldScale, worldTranslate, worldRotate );
		}
		ResetParticles();
	}
}

/*
================
NiParticleSystemController::ReplaceAnim
================
*/
// FUNCTION: STBC 0x7B1D10
void NiParticleSystemController::ReplaceAnim( NiColorKey **keys, unsigned int numKeys, NiColorKey::KeyType keyType ) {
	if ( !colorData ) {
		colorData = new NiColorData;
	}
	colorData->SetAnim( keys, numKeys, keyType );
	lastColorIndex = 0;
}

/*
================
NiParticleSystemController::GetAnim
================
*/
// FUNCTION: STBC 0x7B1DF0
NiColorKey **NiParticleSystemController::GetAnim( unsigned int &numKeys, NiColorKey::KeyType &keyType ) const {
	if ( colorData ) {
		return colorData->GetAnim( numKeys, keyType );
	}
	numKeys = 0;
	keyType = NiColorKey::NOINTERP;
	return 0;
}

/*
================
NiParticleSystemController::GetNumKeys
================
*/
// FUNCTION: STBC 0x7B1E30
unsigned int NiParticleSystemController::GetNumKeys() const {
	return colorData ? colorData->GetNumKeys() : 0;
}

/*
================
NiParticleSystemController::CreateClone
================
*/
// FUNCTION: STBC 0x7B1E50
NiObject *NiParticleSystemController::CreateClone() {
	NiParticleSystemController *clone = new NiParticleSystemController;
	CopyMembers( clone );
	return clone;
}

/*
================
NiParticleSystemController::CopyMembers

Clones the color data, the force and collider chains, the particle
objects and the saved particles' objects.
================
*/
// FUNCTION: STBC 0x7B1EC0
void NiParticleSystemController::CopyMembers( NiParticleSystemController *dest ) {
	NiTimeController::CopyMembers( dest );

	if ( colorData ) {
		dest->SetColorData( (NiColorData *)colorData->CreateClone() );
	}
	dest->SetUnknown10( GetUnknown10() );
	dest->SetInitialSize( GetInitialSize() );
	dest->SetSpeed( GetSpeed() );
	dest->SetSpeedRandom( GetSpeedRandom() );
	dest->SetLifeSpan( GetLifeSpan() );
	dest->SetLifeSpanVar( GetLifeSpanVar() );
	dest->SetBirthRate( GetBirthRate() );
	dest->SetEmitterHeight( GetEmitterHeight() );
	dest->SetEmitterWidth( GetEmitterWidth() );
	dest->SetEmitterDepth( GetEmitterDepth() );
	dest->SetNormalJitter( GetNormalJitter() );
	dest->SetDirDeclinationVar( GetDirDeclinationVar() );
	dest->SetDirDeclination( GetDirDeclination() );
	dest->SetDirPlanarAngleVar( GetDirPlanarAngleVar() );
	dest->SetDirPlanarAngle( GetDirPlanarAngle() );
	dest->SetUnknown108( GetUnknown108() );
	dest->SetRotationPeriod( GetRotationPeriod() );
	dest->SetRotationPeriodVar( GetRotationPeriodVar() );
	dest->SetRunUpTime( GetRunUpTime() );
	dest->SetEmitStop( GetEmitStop() );
	dest->SetUnknown54( GetUnknown54() );
	dest->SetUnknown58( GetUnknown58() );
	dest->SetNumGenerations( GetNumGenerations() );
	dest->SetUseRotationAxis( GetUseRotationAxis() );
	dest->SetNumParticleObjects( GetNumParticleObjects() );
	dest->SetInitialNormal( GetInitialNormal() );
	dest->SetRotationAxis( GetRotationAxis() );
	dest->SetUnknownC0( GetUnknownC0() );
	dest->SetUnknown700( GetUnknown700() );
	dest->SetUnknown7800( GetUnknown7800() );
	dest->SetGrowTime( GetGrowTime() );
	dest->SetFadeTime( GetFadeTime() );
	dest->SetUnknown20( GetUnknown20() );
	dest->SetMaxNumParticles( GetMaxNumParticles() );

	if ( forces ) {
		dest->forces = (NiForce *)forces->Clone();
	}
	if ( colliders ) {
		dest->colliders = (NiForce *)colliders->Clone();
	}
	if ( GetParticleObject() ) {
		dest->SetParticleObject( (NiNode *)GetParticleObject()->Clone() );
	}
	unsigned int i;
	for ( i = 0; i < GetNumParticleObjects(); i++ ) {
		dest->SetParticleObjectAt( (NiAVObject *)GetParticleObjectAt( i )->Clone(), i );
	}

	if ( numSavedParticles > 0 ) {
		dest->particleReset = new Particle[maxNumParticles];
		assert( dest->particleReset );
		dest->numSavedParticles = numSavedParticles;
		for ( i = 0; i < numSavedParticles; i++ ) {
			dest->particleReset[i] = particleReset[i];
			dest->particleReset[i].object = (NiTriShape *)particleReset[i].object->Clone();
		}
	}

	if ( dest->target ) {
		if ( NiIsKindOf( NiParticles, dest->target ) ) {
			dest->particles = (NiParticles *)dest->target;
		} else if ( NiIsKindOf( NiNode, dest->target ) ) {
			dest->node2 = (NiNode *)dest->target;
		} else {
			assert( 0 );
		}
	}
}

/*
================
NiParticleSystemController::CreateFromStream
================
*/
// FUNCTION: STBC 0x7B2320
void NiParticleSystemController::CreateFromStream( NiStream &stream, NiObject *&object ) {
	NiParticleSystemController *controller = new NiParticleSystemController;
	stream.SetLoadRecord( new NiParticleSystemController::LinkRecord );
	controller->LoadBinary( stream );
	object = controller;
}

/*
================
NiParticleSystemController::LoadBinary

The saved particles are read for every slot of the array, which
SaveBinary writes the same way.
================
*/
// FUNCTION: STBC 0x7B2460
// PARKED: inline budget: the /Od body equals AnimOnly 0x4A20AC; retail calls the fourteenth read (normalJitter) out of line, where this build has a margin of 0 and expands it, and expands the saved particle's NiPointer constructor (4 units short here)
void NiParticleSystemController::LoadBinary( NiStream &stream ) {
	NiTimeController::LoadBinary( stream );

	unsigned int count;
	NiStreamLoadBinary( stream, count );
	SetMaxNumParticles( count );
	NiStreamLoadBinary( stream, initialSize );
	NiStreamLoadBinary( stream, speed );
	NiStreamLoadBinary( stream, speedRandom );
	NiStreamLoadBinary( stream, lifeSpan );
	NiStreamLoadBinary( stream, lifeSpanVar );
	NiStreamLoadBinary( stream, birthRate );
	NiStreamLoadBinary( stream, emitterWidth );
	NiStreamLoadBinary( stream, emitterHeight );
	NiStreamLoadBinary( stream, emitterDepth );
	NiStreamLoadBinary( stream, unknown54 );
	NiStreamLoadBinary( stream, unknown58 );
	NiStreamLoadBinary( stream, normalJitter );

	NiPoint3 normal;
	normal.LoadBinary( stream );
	SetInitialNormal( normal );

	NiStreamLoadBinary( stream, numGenerations );
	NiStreamLoadBinary( stream, rotationPeriod );
	NiStreamLoadBinary( stream, rotationPeriodVar );
	NiStreamLoadBinary( stream, useRotationAxis );
	NiStreamLoadBinary( stream, unknown108 );
	rotationAxis.LoadBinary( stream );
	NiStreamLoadBinary( stream, runUpTime );
	NiStreamLoadBinary( stream, emitStop );
	NiStreamLoadBinary( stream, dirDeclinationVar );
	NiStreamLoadBinary( stream, dirDeclination );
	NiStreamLoadBinary( stream, dirPlanarAngleVar );
	NiStreamLoadBinary( stream, dirPlanarAngle );

	NiParticleSystemController::LinkRecord *linkRecord = (NiParticleSystemController::LinkRecord *)stream.GetLoadRecord();
	NiStreamLoadBinary( stream, linkRecord->particleObjectLinkID );
	unsigned int i;
	if ( linkRecord->particleObjectLinkID ) {
		// the count is read into the loop counter (AnimOnly.exe 0x4A2320)
		NiStreamLoadBinary( stream, i );
		SetNumParticleObjects( i );
		for ( i = 0; i < numParticleObjects; i++ ) {
			unsigned int linkID;
			NiStreamLoadBinary( stream, linkID );
			linkRecord->particleObjectLinkIDs.Add( linkID );
		}
	}

	unsigned int hasSavedParticles;
	NiStreamLoadBinary( stream, hasSavedParticles );
	if ( hasSavedParticles ) {
		for ( i = 0; i < maxNumParticles; i++ ) {
			Particle particle;
			NiStreamLoadBinary( stream, particle.rotationSpeed );
			NiStreamLoadBinary( stream, particle.age );
			NiStreamLoadBinary( stream, particle.generation );
			particle.position.LoadBinary( stream );
			particle.direction.LoadBinary( stream );
			NiTriShape *linkID;
			NiStreamLoadBinary( stream, linkID );
			linkRecord->savedParticleLinkIDs.Add( linkID );
			NiStreamLoadBinary( stream, particle.rotation.angle );
			particle.rotation.axis.LoadBinary( stream );
			AddSavedParticle( particle );
		}
	}

	unsigned int numLinks;
	NiForce *linkID;
	NiStreamLoadBinary( stream, numLinks );
	for ( i = 0; i < numLinks; i++ ) {
		NiStreamLoadBinary( stream, linkID );
		linkRecord->forceLinkIDs.Add( linkID );
	}
	NiStreamLoadBinary( stream, numLinks );
	for ( i = 0; i < numLinks; i++ ) {
		NiStreamLoadBinary( stream, linkID );
		linkRecord->colliderLinkIDs.Add( linkID );
	}

	NiStreamLoadBinary( stream, linkRecord->colorDataLinkID );
	NiStreamLoadBinary( stream, growTime );
	NiStreamLoadBinary( stream, fadeTime );
}

/*
================
NiParticleSystemController::LinkObject
================
*/
// FUNCTION: STBC 0x7B2910
// PARKED: address-mode operand order: retail scales the link index once and reuses it ([esi+ecx]) and forms the saved particle's object address as offset + base
void NiParticleSystemController::LinkObject( NiStream &stream ) {
	NiTimeController::LinkObject( stream );

	NiParticleSystemController::LinkRecord *linkRecord = (NiParticleSystemController::LinkRecord *)stream.GetLoadRecord();
	assert( linkRecord );
	particleObject = (NiNode *)stream.GetObjectFromLinkID( linkRecord->particleObjectLinkID );
	unsigned int i;
	NiForce *forceOrCollider;	// (name invented; fits the /Od frame order)
	if ( particleObject ) {
		for ( i = 0; i < numParticleObjects; i++ ) {
			particleObjects[i] = (NiNode *)stream.GetObjectFromLinkID( linkRecord->particleObjectLinkIDs.GetAt( i ) );
		}
	}

	if ( particleReset ) {
		for ( i = 0; i < maxNumParticles; i++ ) {
			particleReset[i].object = (NiTriShape *)stream.GetObjectFromLinkID( (unsigned int)linkRecord->savedParticleLinkIDs.GetAt( i ) );
		}
	}

	for ( i = 0; i < linkRecord->forceLinkIDs.GetSize(); i++ ) {
		forceOrCollider = (NiForce *)stream.GetObjectFromLinkID( (unsigned int)linkRecord->forceLinkIDs.GetAt( i ) );
		AddForce( forceOrCollider );
	}
	for ( i = 0; i < linkRecord->colliderLinkIDs.GetSize(); i++ ) {
		forceOrCollider = (NiForce *)stream.GetObjectFromLinkID( (unsigned int)linkRecord->colliderLinkIDs.GetAt( i ) );
		if ( forceOrCollider ) {
			AddCollider( forceOrCollider );
		}
	}

	colorData = (NiColorData *)stream.GetObjectFromLinkID( linkRecord->colorDataLinkID );
}

/*
================
NiParticleSystemController::RegisterStreamables
================
*/
// FUNCTION: STBC 0x7B2AF0
bool NiParticleSystemController::RegisterStreamables( NiStream &stream ) {
	if ( !NiTimeController::RegisterStreamables( stream ) ) {
		return false;
	}

	if ( particleObject ) {
		particleObject->RegisterStreamables( stream );
	}
	unsigned int i;
	if ( particleObjects ) {
		for ( i = 0; i < numParticleObjects; i++ ) {
			particleObjects[i]->RegisterStreamables( stream );
		}
	}
	if ( particleReset ) {
		for ( i = 0; i < maxNumParticles; i++ ) {
			particleReset[i].object->RegisterStreamables( stream );
		}
	}
	NiForce *pForce;	// NiParticleBomb.cpp's assert names a force pForce
	for ( pForce = forces; pForce; pForce = pForce->GetNext() ) {
		pForce->RegisterStreamables( stream );
	}
	for ( pForce = colliders; pForce; pForce = pForce->GetNext() ) {
		pForce->RegisterStreamables( stream );
	}
	if ( colorData ) {
		colorData->RegisterStreamables( stream );
	}
	return true;
}

/*
================
NiParticleSystemController::SaveBinary

The link IDs are the objects' addresses; the saved particles' array
pointer stands as the flag that they follow.
================
*/
// FUNCTION: STBC 0x7B2BC0
void NiParticleSystemController::SaveBinary( NiStream &stream ) {
	NiTimeController::SaveBinary( stream );

	NiStreamSaveBinary( stream, maxNumParticles );
	NiStreamSaveBinary( stream, initialSize );
	NiStreamSaveBinary( stream, speed );
	NiStreamSaveBinary( stream, speedRandom );
	NiStreamSaveBinary( stream, lifeSpan );
	NiStreamSaveBinary( stream, lifeSpanVar );
	NiStreamSaveBinary( stream, birthRate );
	NiStreamSaveBinary( stream, emitterWidth );
	NiStreamSaveBinary( stream, emitterHeight );
	NiStreamSaveBinary( stream, emitterDepth );
	NiStreamSaveBinary( stream, unknown54 );
	NiStreamSaveBinary( stream, unknown58 );
	NiStreamSaveBinary( stream, normalJitter );
	initialNormal.SaveBinary( stream );
	NiStreamSaveBinary( stream, numGenerations );
	NiStreamSaveBinary( stream, rotationPeriod );
	NiStreamSaveBinary( stream, rotationPeriodVar );
	NiStreamSaveBinary( stream, useRotationAxis );
	NiStreamSaveBinary( stream, unknown108 );
	rotationAxis.SaveBinary( stream );
	NiStreamSaveBinary( stream, runUpTime );
	NiStreamSaveBinary( stream, emitStop );
	NiStreamSaveBinary( stream, dirDeclinationVar );
	NiStreamSaveBinary( stream, dirDeclination );
	NiStreamSaveBinary( stream, dirPlanarAngleVar );
	NiStreamSaveBinary( stream, dirPlanarAngle );

	unsigned int idx;	// (name invented; fits the /Od frame order)
	NiStreamSaveBinary( stream, particleObject );
	if ( particleObject ) {
		NiStreamSaveBinary( stream, numParticleObjects );
		for ( idx = 0; idx < numParticleObjects; idx++ ) {
			NiStreamSaveBinary( stream, particleObjects[idx] );
		}
	}

	NiStreamSaveBinary( stream, particleReset );
	if ( particleReset ) {
		for ( idx = 0; idx < maxNumParticles; idx++ ) {
			Particle &particle = particleReset[idx];
			NiStreamSaveBinary( stream, particle.rotationSpeed );
			NiStreamSaveBinary( stream, particle.age );
			NiStreamSaveBinary( stream, particle.generation );
			particle.position.SaveBinary( stream );
			particle.direction.SaveBinary( stream );
			NiStreamSaveBinary( stream, particle.object );
			NiStreamSaveBinary( stream, particle.rotation.angle );
			particle.rotation.axis.SaveBinary( stream );
		}
	}

	unsigned int count = forces ? forces->GetChainLength() : 0;
	NiStreamSaveBinary( stream, count );
	NiForce *pForce;	// NiParticleBomb.cpp's assert names a force pForce
	for ( pForce = forces; pForce; pForce = pForce->GetNext() ) {
		NiStreamSaveBinary( stream, pForce );
	}
	count = colliders ? colliders->GetChainLength() : 0;
	NiStreamSaveBinary( stream, count );
	for ( pForce = colliders; pForce; pForce = pForce->GetNext() ) {
		NiStreamSaveBinary( stream, pForce );
	}

	NiStreamSaveBinary( stream, colorData );
	NiStreamSaveBinary( stream, growTime );
	NiStreamSaveBinary( stream, fadeTime );
}

/*
================
NiParticleSystemController::IsEqual

The particle objects, forces and saved particles are not compared, only
their counts.
================
*/
// FUNCTION: STBC 0x7B2F40
bool NiParticleSystemController::IsEqual( NiObject *object ) {
	if ( !NiTimeController::IsEqual( object ) ) {
		return false;
	}

	NiParticleSystemController *controller = (NiParticleSystemController *)object;
	if ( maxNumParticles != controller->maxNumParticles
		|| numParticleObjects != controller->numParticleObjects
		|| GetUnknown10() != controller->GetUnknown10()
		|| GetUnknown20() != controller->GetUnknown20()
		|| initialSize != controller->initialSize
		|| speed != controller->speed
		|| speedRandom != controller->speedRandom
		|| lifeSpan != controller->lifeSpan
		|| lifeSpanVar != controller->lifeSpanVar
		|| birthRate != controller->birthRate
		|| emitterWidth != controller->emitterWidth
		|| emitterHeight != controller->emitterHeight
		|| emitterDepth != controller->emitterDepth
		|| unknown54 != controller->unknown54
		|| unknown58 != controller->unknown58
		|| GetUnknownC0() != controller->GetUnknownC0()
		|| normalJitter != controller->normalJitter
		|| initialNormal != controller->initialNormal
		|| numGenerations != controller->numGenerations
		|| GetUnknown700() != controller->GetUnknown700()
		|| rotationPeriod != controller->rotationPeriod
		|| rotationPeriodVar != controller->rotationPeriodVar
		|| useRotationAxis != controller->useRotationAxis
		|| unknown108 != controller->unknown108
		|| rotationAxis != controller->rotationAxis
		|| runUpTime != controller->runUpTime
		|| emitStop != controller->emitStop
		|| dirDeclinationVar != controller->dirDeclinationVar
		|| dirDeclination != controller->dirDeclination
		|| dirPlanarAngleVar != controller->dirPlanarAngleVar
		|| dirPlanarAngle != controller->dirPlanarAngle
		|| GetUnknown7800() != controller->GetUnknown7800()
		|| growTime != controller->growTime
		|| fadeTime != controller->fadeTime ) {
		return false;
	}
	if ( !colorData->IsEqual( controller->colorData ) ) {
		return false;
	}
	return true;
}

/*
================
NiParticleSystemController::GetViewerStrings
================
*/
// FUNCTION: STBC 0x7B32C0
void NiParticleSystemController::GetViewerStrings( NiTArray<char *> *strings ) {
	NiTimeController::GetViewerStrings( strings );
	strings->Add( NiGetViewerString( rtti.GetName() ) );
}
