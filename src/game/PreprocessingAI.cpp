/*
===============================================================================

	PreprocessingAI.cpp

===============================================================================
*/

#include <iostream>
#include <string.h>

#include "AILog.h"
#include "PreprocessingAI.h"
#include "PyEmbed.h"
#include "TGStream.h"
#include "UtopiaModule.h"
#include "NiMain.h"
#include "NiListener.h"
#include "NiSoundSystem.h"
#include "NiSource.h"

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x0048f280 _$E32
// FUNCTION: STBC 0x0048f290 _$E29
// FUNCTION: STBC 0x0048f2a0 _$E31
// FUNCTION: STBC 0x0048f2b0 _$E30
// FUNCTION: STBC 0x0048f2c0 _$E38
// FUNCTION: STBC 0x0048f2d0 _$E35
// FUNCTION: STBC 0x0048f2e0 _$E37
// FUNCTION: STBC 0x0048f2f0 _$E36

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x0048f300 _$E88
// FUNCTION: STBC 0x0048f310 _$E87
// FUNCTION: STBC 0x0048f320 _$E139
// FUNCTION: STBC 0x0048f330 _$E138
// FUNCTION: STBC 0x0048f340 _$E92
// FUNCTION: STBC 0x0048f350 _$E91
// FUNCTION: STBC 0x0048f360 _$E96
// FUNCTION: STBC 0x0048f370 _$E95
// FUNCTION: STBC 0x0048f380 _$E100
// FUNCTION: STBC 0x0048f390 _$E99
// FUNCTION: STBC 0x0048f3a0 _$E104
// FUNCTION: STBC 0x0048f3b0 _$E103
// FUNCTION: STBC 0x0048f3c0 _$E126
// FUNCTION: STBC 0x0048f3d0 _$E125
// FUNCTION: STBC 0x0048f3e0 _$E146
// FUNCTION: STBC 0x0048f3f0 _$E145
// FUNCTION: STBC 0x0048f400 _$E159
// FUNCTION: STBC 0x0048f410 _$E158
// FUNCTION: STBC 0x0048f420 _$E131
// FUNCTION: STBC 0x0048f430 _$E130
// FUNCTION: STBC 0x0048f440 _$E242
// FUNCTION: STBC 0x0048f450 _$E241
// FUNCTION: STBC 0x0048f460 _$E135
// FUNCTION: STBC 0x0048f470 _$E134
// FUNCTION: STBC 0x0048f480 _$E246
// FUNCTION: STBC 0x0048f490 _$E245
// FUNCTION: STBC 0x0048f4a0 _$E253
// FUNCTION: STBC 0x0048f4b0 _$E252
// FUNCTION: STBC 0x0048f4c0 _$E284
// FUNCTION: STBC 0x0048f4d0 _$E283
// FUNCTION: STBC 0x0048f4e0 _$E288
// FUNCTION: STBC 0x0048f4f0 _$E287
// FUNCTION: STBC 0x0048f500 _$E164
// FUNCTION: STBC 0x0048f510 _$E163
// FUNCTION: STBC 0x0048f520 _$E273
// FUNCTION: STBC 0x0048f530 _$E272
// FUNCTION: STBC 0x0048f540 _$E277
// FUNCTION: STBC 0x0048f550 _$E276
// FUNCTION: STBC 0x0048f560 _$E300
// FUNCTION: STBC 0x0048f570 _$E299
// FUNCTION: STBC 0x0048f580 _$E307
// FUNCTION: STBC 0x0048f590 _$E306
// FUNCTION: STBC 0x0048f5a0 _$E347
// FUNCTION: STBC 0x0048f5b0 _$E346
// FUNCTION: STBC 0x0048f5c0 _$E353
// FUNCTION: STBC 0x0048f5d0 _$E352
// FUNCTION: STBC 0x0048f5e0 _$E292
// FUNCTION: STBC 0x0048f5f0 _$E291
// FUNCTION: STBC 0x0048f600 _$E296
// FUNCTION: STBC 0x0048f610 _$E295
// FUNCTION: STBC 0x0048f620 _$E311
// FUNCTION: STBC 0x0048f630 _$E310
// FUNCTION: STBC 0x0048f640 _$E315
// FUNCTION: STBC 0x0048f650 _$E314
// FUNCTION: STBC 0x0048f660 _$E319
// FUNCTION: STBC 0x0048f670 _$E318
// FUNCTION: STBC 0x0048f680 _$E323
// FUNCTION: STBC 0x0048f690 _$E322
// FUNCTION: STBC 0x0048f6a0 _$E327
// FUNCTION: STBC 0x0048f6b0 _$E326
// FUNCTION: STBC 0x0048f6c0 _$E331
// FUNCTION: STBC 0x0048f6d0 _$E330
// FUNCTION: STBC 0x0048f6e0 _$E335
// FUNCTION: STBC 0x0048f6f0 _$E334
// FUNCTION: STBC 0x0048f700 _$E339
// FUNCTION: STBC 0x0048f710 _$E338
// FUNCTION: STBC 0x0048f720 _$E169
// FUNCTION: STBC 0x0048f730 _$E168
// FUNCTION: STBC 0x0048f740 _$E343
// FUNCTION: STBC 0x0048f750 _$E342
// FUNCTION: STBC 0x0048f760 _$E174
// FUNCTION: STBC 0x0048f770 _$E173
// FUNCTION: STBC 0x0048f780 _$E357
// FUNCTION: STBC 0x0048f790 _$E356
// FUNCTION: STBC 0x0048f7a0 _$E361
// FUNCTION: STBC 0x0048f7b0 _$E360
// FUNCTION: STBC 0x0048f7c0 _$E365
// FUNCTION: STBC 0x0048f7d0 _$E364
// FUNCTION: STBC 0x0048f7e0 _$E369
// FUNCTION: STBC 0x0048f7f0 _$E368
// FUNCTION: STBC 0x0048f800 _$E179
// FUNCTION: STBC 0x0048f810 _$E178
// FUNCTION: STBC 0x0048f820 _$E373
// FUNCTION: STBC 0x0048f830 _$E372
// FUNCTION: STBC 0x0048f840 _$E377
// FUNCTION: STBC 0x0048f850 _$E376
// FUNCTION: STBC 0x0048f860 _$E381
// FUNCTION: STBC 0x0048f870 _$E380
// FUNCTION: STBC 0x0048f880 _$E185
// FUNCTION: STBC 0x0048f890 _$E184
// FUNCTION: STBC 0x0048f8a0 _$E190
// FUNCTION: STBC 0x0048f8b0 _$E189
// FUNCTION: STBC 0x0048f8c0 _$E200
// FUNCTION: STBC 0x0048f8d0 _$E199
// FUNCTION: STBC 0x0048f910 _$E385
// FUNCTION: STBC 0x0048f920 _$E384
// FUNCTION: STBC 0x0048f930 _$E205
// FUNCTION: STBC 0x0048f940 _$E204
// FUNCTION: STBC 0x0048f950 _$E389
// FUNCTION: STBC 0x0048f960 _$E388
// FUNCTION: STBC 0x0048f970 _$E393
// FUNCTION: STBC 0x0048f980 _$E392
// FUNCTION: STBC 0x0048f990 _$E210
// FUNCTION: STBC 0x0048f9a0 _$E209
// FUNCTION: STBC 0x0048f9b0 _$E397
// FUNCTION: STBC 0x0048f9c0 _$E396
// FUNCTION: STBC 0x0048f9d0 _$E195
// FUNCTION: STBC 0x0048f9e0 _$E194
// FUNCTION: STBC 0x0048f9f0 _$E401
// FUNCTION: STBC 0x0048fa00 _$E400
// FUNCTION: STBC 0x0048fa10 _$E405
// FUNCTION: STBC 0x0048fa20 _$E404
// FUNCTION: STBC 0x0048fa30 _$E215
// FUNCTION: STBC 0x0048fa40 _$E214
// FUNCTION: STBC 0x0048fa50 _$E220
// FUNCTION: STBC 0x0048fa60 _$E219
// FUNCTION: STBC 0x0048fa70 _$E409
// FUNCTION: STBC 0x0048fa80 _$E408
// FUNCTION: STBC 0x0048fa90 _$E413
// FUNCTION: STBC 0x0048faa0 _$E412
// FUNCTION: STBC 0x0048fab0 _$E417
// FUNCTION: STBC 0x0048fac0 _$E416
// FUNCTION: STBC 0x0048fad0 _$E421
// FUNCTION: STBC 0x0048fae0 _$E420
// FUNCTION: STBC 0x0048faf0 _$E425
// FUNCTION: STBC 0x0048fb00 _$E424
// FUNCTION: STBC 0x0048fb10 _$E429
// FUNCTION: STBC 0x0048fb20 _$E428
// FUNCTION: STBC 0x0048fb30 _$E433
// FUNCTION: STBC 0x0048fb40 _$E432
// FUNCTION: STBC 0x0048fb50 _$E437
// FUNCTION: STBC 0x0048fb60 _$E436
// FUNCTION: STBC 0x0048fb70 _$E225
// FUNCTION: STBC 0x0048fb80 _$E224
// FUNCTION: STBC 0x0048fb90 _$E441
// FUNCTION: STBC 0x0048fba0 _$E440
// FUNCTION: STBC 0x0048fbb0 _$E230
// FUNCTION: STBC 0x0048fbc0 _$E229
// FUNCTION: STBC 0x0048fbd0 _$E235
// FUNCTION: STBC 0x0048fbe0 _$E234
// FUNCTION: STBC 0x0048fbf0 _$E445
// FUNCTION: STBC 0x0048fc00 _$E444
// FUNCTION: STBC 0x0048fc10 _$E450
// FUNCTION: STBC 0x0048fc20 _$E449
// FUNCTION: STBC 0x0048fc30 _$E454
// FUNCTION: STBC 0x0048fc40 _$E453

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x0048f8e0 _$E465
// FUNCTION: STBC 0x0048f900 _$E464

// DATA: STBC 0x00982a1c
OptimizedVersion *PreprocessingAI::optimizedVersions;

// FUNCTION: STBC 0x0048e250 _$E457
// FUNCTION: STBC 0x0048e260 _$E456
static AICreateFunctionRegistration preprocessingAIRegistration( AI_TYPE_PREPROCESSING, PreprocessingAI::Create );

/*
================
PreprocessingAI::PreprocessingAI
================
*/
// FUNCTION: STBC 0x0048e2b0 ??0PreprocessingAI@@QAE@PAVPhysicsObjectClass@@PAD@Z
PreprocessingAI::PreprocessingAI( PhysicsObjectClass *object, char *name_ ) : ArtificialIntelligence( object, name_ ) {
	preprocessingInstance = NULL;
	preprocessingMethod = NULL;
	hasActivate = false;
	hasDeactivate = false;
	hasGetNextUpdateTime = false;
	hasReset = false;
	hasGotFocus = false;
	hasLostFocus = false;
	hasGetStatusInfo = false;
	nextUpdateTime = 0.0f;
	forceUpdate = false;
	forcedDormantStatus = FDS_NORMAL;
	preprocessStatus = PS_NORMAL;
	containedAI = NULL;
}

/*
================
PreprocessingAI::GetAIType
================
*/
// FUNCTION: STBC 0x0048e300
int PreprocessingAI::GetAIType( void ) {
	return AI_TYPE_PREPROCESSING;
}

/*
================
PreprocessingAI::~PreprocessingAI

Deletes the contained AI.
================
*/
// FUNCTION: STBC 0x0048e340
// FUNCTION: STBC 0x0048e320 ??_GPreprocessingAI@@UAEPAXI@Z
PreprocessingAI::~PreprocessingAI( void ) {
	if ( preprocessingInstance != NULL ) {
		Py_DECREF( preprocessingInstance );
		preprocessingInstance = NULL;
	}
	if ( preprocessingMethod != NULL ) {
		delete [] preprocessingMethod;
		preprocessingMethod = NULL;
	}
	delete containedAI;
}

/*
================
PreprocessingAI::Cast
================
*/
// FUNCTION: STBC 0x0048e3e0
PreprocessingAI *PreprocessingAI::Cast( ArtificialIntelligence *ai ) {
	if ( ai != NULL && ai->IsAIType( AI_TYPE_PREPROCESSING ) ) {
		return static_cast<PreprocessingAI *>( ai );
	}
	return NULL;
}

/*
================
PreprocessingAI::SetPreprocessingMethod

The script instance gets the AI's shadow instance as "pCodeAI", and its
CodeAISet is called when it has one.
================
*/
// FUNCTION: STBC 0x0048e400
void PreprocessingAI::SetPreprocessingMethod( PyObject *instance, char *method ) {
	if ( preprocessingInstance != NULL ) {
		Py_DECREF( preprocessingInstance );
		preprocessingInstance = NULL;
	}
	preprocessingInstance = instance;
	Py_INCREF( instance );
	if ( preprocessingMethod != NULL ) {
		delete [] preprocessingMethod;
		preprocessingMethod = NULL;
	}
	preprocessingMethod = new char[strlen( method ) + 1];
	strcpy( preprocessingMethod, method );

	hasActivate = PyEmbed::HasAttribute( preprocessingInstance, "Activate" );
	hasDeactivate = PyEmbed::HasAttribute( preprocessingInstance, "Deactivate" );
	hasGetNextUpdateTime = PyEmbed::HasAttribute( preprocessingInstance, "GetNextUpdateTime" );
	hasReset = PyEmbed::HasAttribute( preprocessingInstance, "Reset" );
	hasGotFocus = PyEmbed::HasAttribute( preprocessingInstance, "GotFocus" );
	hasLostFocus = PyEmbed::HasAttribute( preprocessingInstance, "LostFocus" );
	hasGetStatusInfo = PyEmbed::HasAttribute( preprocessingInstance, "GetStatusInfo" );

	if ( PyEmbed::SetAttribute( preprocessingInstance, "pCodeAI", "O", PyEmbed::NewShadowInstance( this, "PreprocessingAI" ) ) == -1 ) {
		PyErr_Print();
	}
	if ( PyEmbed::HasAttribute( preprocessingInstance, "CodeAISet" ) ) {
		if ( PyEmbed::CallMethod( preprocessingInstance, "CodeAISet", NULL, NULL, "()" ) == -1 ) {
			PyErr_Print();
		}
	}
}

/*
================
PreprocessingAI::SetContainedAI
================
*/
// FUNCTION: STBC 0x0048e570
void PreprocessingAI::SetContainedAI( ArtificialIntelligence *ai ) {
	delete containedAI;
	containedAI = ai->GetOptimizedVersion();
	containedAI->SetParentID( GetID() );
}

/*
================
PreprocessingAI::GetAllAIsInTree
================
*/
// FUNCTION: STBC 0x0048e5a0
void PreprocessingAI::GetAllAIsInTree( NiTList<ArtificialIntelligence *> &ais ) {
	ais.AddTail( this );
	if ( containedAI != NULL ) {
		containedAI->GetAllAIsInTree( ais );
	}
}

/*
================
PreprocessingAI::GetFocusAIs
================
*/
// FUNCTION: STBC 0x0048e610
void PreprocessingAI::GetFocusAIs( NiTList<ArtificialIntelligence *> &ais ) {
	if ( HasFocus() ) {
		ais.AddTail( this );
		if ( containedAI->HasFocus() ) {
			containedAI->GetFocusAIs( ais );
		}
	}
}

/*
================
PreprocessingAI::CallExternalFunction

True unless the script method fails.
================
*/
// FUNCTION: STBC 0x0048e680
bool PreprocessingAI::CallExternalFunction( char *functionName, PyObject *arguments ) {
	if ( preprocessingInstance != NULL ) {
		PyObject *function;
		if ( externalFunctions.GetAt( functionName, function ) ) {
			PyObject *nameObject = PyDict_GetItemString( function, "Name" );
			if ( nameObject != NULL ) {
				char *method = PyString_AsString( nameObject );
				if ( PyEmbed::CallMethod( preprocessingInstance, method, "", NULL, "(O)", arguments ) == -1 ) {
					return false;
				}
			}
		}
	}
	return true;
}

/*
================
PreprocessingAI::SetActive
================
*/
// FUNCTION: STBC 0x0048e710
void PreprocessingAI::SetActive( void ) {
	AILog log( "PreprocessingAI(%s)::SetActive", name );
	active = true;
	if ( hasActivate ) {
		if ( PyEmbed::CallMethod( preprocessingInstance, "Activate", "", NULL, "()" ) == -1 ) {
			hasActivate = false;
			PyErr_Print();
			PyObject *description = PyObject_Str( preprocessingInstance );
			Py_DECREF( description );
		}
	}
	if ( containedAI != NULL && !containedAI->IsActive() ) {
		containedAI->SetActive();
	}
}

/*
================
PreprocessingAI::SetInactive
================
*/
// FUNCTION: STBC 0x0048e7d0
void PreprocessingAI::SetInactive( void ) {
	AILog log( "PreprocessingAI(%s)::SetInactive", name );
	active = false;
	if ( hasDeactivate ) {
		if ( PyEmbed::CallMethod( preprocessingInstance, "Deactivate", "", NULL, "()" ) == -1 ) {
			hasDeactivate = false;
			PyErr_Print();
			PyObject *description = PyObject_Str( preprocessingInstance );
			Py_DECREF( description );
		}
	}
	nextUpdateTime = 0.0f;
	if ( containedAI != NULL && containedAI->IsActive() ) {
		containedAI->SetInactive();
	}
}

/*
================
PreprocessingAI::GotFocus

The preprocessing method is called at the next update.
================
*/
// FUNCTION: STBC 0x0048e890
void PreprocessingAI::GotFocus( void ) {
	AILog log( "PreprocessingAI(%s)::GotFocus", name );
	focus = true;
	nextUpdateTime = 0.0f;
	if ( hasGotFocus ) {
		if ( PyEmbed::CallMethod( preprocessingInstance, "GotFocus", "", NULL, "()" ) == -1 ) {
			hasGotFocus = false;
			PyErr_Print();
			PyObject *description = PyObject_Str( preprocessingInstance );
			Py_DECREF( description );
		}
	}
}

/*
================
PreprocessingAI::LostFocus
================
*/
// FUNCTION: STBC 0x0048e950
void PreprocessingAI::LostFocus( void ) {
	AILog log( "PreprocessingAI(%s)::LostFocus", name );
	if ( containedAI != NULL && containedAI->HasFocus() ) {
		containedAI->LostFocus();
	}
	focus = false;
	if ( hasLostFocus ) {
		if ( PyEmbed::CallMethod( preprocessingInstance, "LostFocus", "", NULL, "()" ) == -1 ) {
			hasLostFocus = false;
			PyErr_Print();
			PyObject *description = PyObject_Str( preprocessingInstance );
			Py_DECREF( description );
		}
	}
}

/*
================
PreprocessingAI::IsInterruptable
================
*/
// FUNCTION: STBC 0x0048ea10
bool PreprocessingAI::IsInterruptable( void ) {
	bool result = true;
	result &= interruptable;
	if ( result && IsActive() ) {
		result &= containedAI->IsInterruptable();
	}
	return result;
}

/*
================
PreprocessingAI::Update

A contained AI that cannot be interrupted keeps running whatever the
preprocessing says.
================
*/
// FUNCTION: STBC 0x0048ea30
int PreprocessingAI::Update( double time ) {
	AILog log( "PreprocessingAI(%s)::Update", name );
	int result = US_ACTIVE;
	int status = CallPreprocessingMethod( time );
	if ( containedAI != NULL && containedAI->IsActive() && !containedAI->IsInterruptable() ) {
		if ( !containedAI->HasFocus() ) {
			containedAI->GotFocus();
		}
		result = containedAI->Update( time );
	} else {
		switch ( status ) {
		case PS_NORMAL:
			if ( containedAI != NULL ) {
				if ( !containedAI->HasFocus() ) {
					containedAI->GotFocus();
				}
				result = containedAI->Update( time );
			}
			break;
		case PS_SKIP_ACTIVE:
			result = US_ACTIVE;
			break;
		case PS_SKIP_DORMANT:
			result = US_DORMANT;
			break;
		default:
			result = US_DONE;
			break;
		}
	}
	return result;
}

/*
================
PreprocessingAI::GetOptimizedVersion
================
*/
// FUNCTION: STBC 0x0048eb20
ArtificialIntelligence *PreprocessingAI::GetOptimizedVersion( void ) {
	if ( preprocessingInstance != NULL && PyInstance_Check( preprocessingInstance ) ) {
		char *className = PyString_AsString( ( (PyInstanceObject *)preprocessingInstance )->in_class->cl_name );
		if ( className != NULL ) {
			for ( OptimizedVersion *entry = optimizedVersions; entry != NULL; entry = entry->next ) {
				if ( strcmp( entry->className, className ) == 0 ) {
					if ( entry->create != NULL ) {
						return entry->create( this );
					}
					break;
				}
			}
		}
	}
	return this;
}

/*
================
PreprocessingAI::Reset
================
*/
// FUNCTION: STBC 0x0048ebb0
void PreprocessingAI::Reset( void ) {
	if ( preprocessingInstance != NULL && hasReset ) {
		if ( PyEmbed::CallMethod( preprocessingInstance, "Reset", "", NULL, "()" ) == -1 ) {
			hasReset = false;
			PyErr_Print();
			PyObject *description = PyObject_Str( preprocessingInstance );
			Py_DECREF( description );
		}
	}
	if ( containedAI != NULL ) {
		containedAI->Reset();
	}
}

/*
================
PreprocessingAI::IsDormant
================
*/
// FUNCTION: STBC 0x0048ec20
// PARKED: logic, calls and blocks match; retail loads the contained AI into ecx where this source reuses esi (this) for it
bool PreprocessingAI::IsDormant( void ) {
	bool dormant = ( preprocessStatus == PS_SKIP_DORMANT ) & !forceUpdate;
	AILog log( "PreprocessingAI(%s)::IsDormant (%s)", name, dormant ? "true" : "maybe" );
	if ( forcedDormantStatus != FDS_NORMAL ) {
		dormant = forcedDormantStatus == FDS_TRUE;
	} else if ( dormant ) {
		if ( active && containedAI != NULL && !containedAI->IsInterruptable() ) {
			dormant = false;
		}
	} else if ( containedAI != NULL && containedAI->IsDormant() ) {
		dormant = true;
	}
	return dormant;
}

/*
================
PreprocessingAI::CallPreprocessingMethod

While the AI tree log is open, the script's status text is logged too.
================
*/
// FUNCTION: STBC 0x0048ece0
int PreprocessingAI::CallPreprocessingMethod( double time ) {
	int status = preprocessStatus;
	if ( forceUpdate || g_kUtopiaModule.GetGameTime() >= nextUpdateTime ) {
		if ( preprocessingInstance != NULL && preprocessingMethod != NULL ) {
			int result;
			if ( PyEmbed::CallMethod( preprocessingInstance, preprocessingMethod, "i", &result, "(f)", time ) != -1 ) {
				status = result;
			} else {
				PyErr_Print();
				PyObject *description = PyObject_Str( preprocessingInstance );
				Py_DECREF( description );
			}

			if ( hasGetNextUpdateTime ) {
				float delay = 0.0f;
				if ( PyEmbed::CallMethod( preprocessingInstance, "GetNextUpdateTime", "f", &delay, "()" ) == -1 ) {
					PyErr_Print();
					PyObject *description = PyObject_Str( preprocessingInstance );
					Py_DECREF( description );
					delay = 0.0f;
					hasGetNextUpdateTime = false;
				}
				nextUpdateTime = g_kUtopiaModule.GetGameTime() + delay;
			}
		}
	}

	if ( hasGetStatusInfo && AILog::IsOpen() ) {
		PyObject *statusInfo = NULL;
		if ( PyEmbed::CallMethod( preprocessingInstance, "GetStatusInfo", "O", &statusInfo, "()" ) != -1 && PyString_Check( statusInfo ) ) {
			AILog( "%s", PyString_AsString( statusInfo ) );
		} else {
			hasGetStatusInfo = false;
			PyErr_Print();
		}
		Py_XDECREF( statusInfo );
	}

	preprocessStatus = status;
	forceUpdate = false;
	return status;
}

/*
================
PreprocessingAI_SetPreprocessingMethod

The AI's shadow instance, the script instance and the method's name.
================
*/
// FUNCTION: STBC 0x0048ee90
PyObject *PreprocessingAI_SetPreprocessingMethod( PyObject *self, PyObject *args ) {
	PyObject *instance = NULL;
	char *method = NULL;
	PyObject *aiInstance = NULL;
	PreprocessingAI *ai;
	// PyArg_ParseTuple returns 0 on failure, never -1, and the AI is not
	// checked.
	if ( PyArg_ParseTuple( args, "OOs", &aiInstance, &instance, &method ) != -1 ) {
		PyEmbed::GetTypedObjectPointer( aiInstance, (void **)&ai, "PreprocessingAI" );
		ai->SetPreprocessingMethod( instance, method );
	}
	Py_INCREF( Py_None );
	return Py_None;
}

/*
================
PreprocessingAI_GetPreprocessingInstance

The AI's script instance, or None.
================
*/
// FUNCTION: STBC 0x0048ef10
PyObject *PreprocessingAI_GetPreprocessingInstance( PyObject *self, PyObject *args ) {
	PyObject *result = Py_None;
	PyObject *instance = NULL;
	if ( PyArg_ParseTuple( args, "O", &instance ) != -1 ) {
		PreprocessingAI *ai;
		PyEmbed::GetTypedObjectPointer( instance, (void **)&ai, "PreprocessingAI" );
		result = ai->GetPreprocessingInstance();
		if ( result == NULL ) {
			result = Py_None;
		}
	}
	Py_INCREF( result );
	return result;
}

/*
================
PreprocessingAI::Serialize
================
*/
// FUNCTION: STBC 0x0048ef80
bool PreprocessingAI::Serialize( TGStream *stream ) {
	if ( !ArtificialIntelligence::Serialize( stream ) ) {
		return false;
	}
	if ( preprocessingInstance != NULL ) {
		stream->WriteBool( true );
		if ( !PyEmbed::SerializePython( preprocessingInstance, stream, 0 ) ) {
			return false;
		}
	} else {
		stream->WriteBool( false );
	}
	stream->WriteAllocatedString( preprocessingMethod );
	stream->WriteBool( hasActivate );
	stream->WriteBool( hasDeactivate );
	stream->WriteBool( hasGetNextUpdateTime );
	stream->WriteBool( hasReset );
	stream->WriteBool( hasGotFocus );
	stream->WriteBool( hasLostFocus );
	stream->WriteBool( hasGetStatusInfo );
	stream->WriteFloat( nextUpdateTime );
	stream->WriteBool( forceUpdate );
	stream->WriteInt( forcedDormantStatus );
	stream->WriteLong( preprocessStatus );
	if ( containedAI != NULL ) {
		stream->WriteBool( true );
		if ( !containedAI->Serialize( stream ) ) {
			return false;
		}
	} else {
		stream->WriteBool( false );
	}
	return true;
}

/*
================
PreprocessingAI::PreprocessingAI
================
*/
// FUNCTION: STBC 0x0048f080 ??0PreprocessingAI@@QAE@PAVTGStream@@PA_N@Z
PreprocessingAI::PreprocessingAI( TGStream *stream, bool *ok ) : ArtificialIntelligence( stream, ok ) {
	preprocessingInstance = NULL;
	preprocessingMethod = NULL;
	hasActivate = false;
	hasDeactivate = false;
	hasGetNextUpdateTime = false;
	hasReset = false;
	hasGotFocus = false;
	hasLostFocus = false;
	nextUpdateTime = 0.0f;
	preprocessStatus = PS_NORMAL;
	containedAI = NULL;
	if ( *ok ) {
		if ( stream->ReadBool() == true ) {
			preprocessingInstance = PyEmbed::UnserializePython( stream, 0 );
			*ok &= preprocessingInstance != NULL;
			if ( !*ok ) {
				return;
			}
		}
		preprocessingMethod = stream->ReadAllocatedString( -1 );
		hasActivate = stream->ReadBool();
		hasDeactivate = stream->ReadBool();
		hasGetNextUpdateTime = stream->ReadBool();
		hasReset = stream->ReadBool();
		hasGotFocus = stream->ReadBool();
		hasLostFocus = stream->ReadBool();
		hasGetStatusInfo = stream->ReadBool();
		nextUpdateTime = stream->ReadFloat();
		forceUpdate = stream->ReadBool();
		forcedDormantStatus = stream->ReadInt();
		preprocessStatus = stream->ReadLong();
		if ( stream->ReadBool() == true ) {
			containedAI = CreateFromStream( stream );
			if ( containedAI == NULL ) {
				*ok = false;
			}
		}
	}
}

/*
================
PreprocessingAI::Create
================
*/
// FUNCTION: STBC 0x0048f1d0
ArtificialIntelligence *PreprocessingAI::Create( TGStream *stream ) {
	bool ok = true;
	PreprocessingAI *ai = new PreprocessingAI( stream, &ok );
	if ( !ok ) {
		delete ai;
		ai = NULL;
	}
	return ai;
}

/*
================
PreprocessingAI::FixUpPointers
================
*/
// FUNCTION: STBC 0x0048f250
bool PreprocessingAI::FixUpPointers( void ) {
	if ( containedAI != NULL && !containedAI->FixUpPointers() ) {
		return false;
	}
	return true;
}

/*
================
PreprocessingAI::PostFixUp
================
*/
// FUNCTION: STBC 0x0048f270
void PreprocessingAI::PostFixUp( void ) {
	if ( containedAI != NULL ) {
		containedAI->PostFixUp();
	}
}
