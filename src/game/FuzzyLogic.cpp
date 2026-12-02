/*
===============================================================================

	FuzzyLogic.cpp

===============================================================================
*/

#include <iostream>
#include "FuzzyLogic.h"
#include "AppConstants.h"
#include "Python.h"

#include <string.h>
#include "NiMain.h"
#include "NiListener.h"
#include "NiSoundSystem.h"
#include "NiSource.h"

// The standard streams' initialisers and exit-time destructors (<iostream>).
// FUNCTION: STBC 0x0047d0e0 _$E32
// FUNCTION: STBC 0x0047d0f0 _$E29
// FUNCTION: STBC 0x0047d100 _$E31
// FUNCTION: STBC 0x0047d110 _$E30
// FUNCTION: STBC 0x0047d120 _$E38
// FUNCTION: STBC 0x0047d130 _$E35
// FUNCTION: STBC 0x0047d140 _$E37
// FUNCTION: STBC 0x0047d150 _$E36

// The NetImmerse headers' class registrations (NiRegisterStream, NiStreamMacros.h).
// FUNCTION: STBC 0x0047d160 _$E52
// FUNCTION: STBC 0x0047d170 _$E51
// FUNCTION: STBC 0x0047d180 _$E56
// FUNCTION: STBC 0x0047d190 _$E55
// FUNCTION: STBC 0x0047d1a0 _$E60
// FUNCTION: STBC 0x0047d1b0 _$E59
// FUNCTION: STBC 0x0047d1c0 _$E64
// FUNCTION: STBC 0x0047d1d0 _$E63
// FUNCTION: STBC 0x0047d1e0 _$E68
// FUNCTION: STBC 0x0047d1f0 _$E67
// FUNCTION: STBC 0x0047d200 _$E72
// FUNCTION: STBC 0x0047d210 _$E71
// FUNCTION: STBC 0x0047d220 _$E94
// FUNCTION: STBC 0x0047d230 _$E93
// FUNCTION: STBC 0x0047d240 _$E101
// FUNCTION: STBC 0x0047d250 _$E100
// FUNCTION: STBC 0x0047d260 _$E114
// FUNCTION: STBC 0x0047d270 _$E113
// FUNCTION: STBC 0x0047d280 _$E119
// FUNCTION: STBC 0x0047d290 _$E118
// FUNCTION: STBC 0x0047d2a0 _$E206
// FUNCTION: STBC 0x0047d2b0 _$E205
// FUNCTION: STBC 0x0047d2c0 _$E210
// FUNCTION: STBC 0x0047d2d0 _$E209
// FUNCTION: STBC 0x0047d2e0 _$E214
// FUNCTION: STBC 0x0047d2f0 _$E213
// FUNCTION: STBC 0x0047d300 _$E221
// FUNCTION: STBC 0x0047d310 _$E220
// FUNCTION: STBC 0x0047d320 _$E243
// FUNCTION: STBC 0x0047d330 _$E242
// FUNCTION: STBC 0x0047d340 _$E247
// FUNCTION: STBC 0x0047d350 _$E246
// FUNCTION: STBC 0x0047d360 _$E124
// FUNCTION: STBC 0x0047d370 _$E123
// FUNCTION: STBC 0x0047d380 _$E232
// FUNCTION: STBC 0x0047d390 _$E231
// FUNCTION: STBC 0x0047d3a0 _$E236
// FUNCTION: STBC 0x0047d3b0 _$E235
// FUNCTION: STBC 0x0047d3c0 _$E259
// FUNCTION: STBC 0x0047d3d0 _$E258
// FUNCTION: STBC 0x0047d3e0 _$E266
// FUNCTION: STBC 0x0047d3f0 _$E265
// FUNCTION: STBC 0x0047d400 _$E306
// FUNCTION: STBC 0x0047d410 _$E305
// FUNCTION: STBC 0x0047d420 _$E312
// FUNCTION: STBC 0x0047d430 _$E311
// FUNCTION: STBC 0x0047d440 _$E251
// FUNCTION: STBC 0x0047d450 _$E250
// FUNCTION: STBC 0x0047d460 _$E255
// FUNCTION: STBC 0x0047d470 _$E254
// FUNCTION: STBC 0x0047d480 _$E270
// FUNCTION: STBC 0x0047d490 _$E269
// FUNCTION: STBC 0x0047d4a0 _$E274
// FUNCTION: STBC 0x0047d4b0 _$E273
// FUNCTION: STBC 0x0047d4f0 _$E278
// FUNCTION: STBC 0x0047d500 _$E277
// FUNCTION: STBC 0x0047d510 _$E282
// FUNCTION: STBC 0x0047d520 _$E281
// FUNCTION: STBC 0x0047d530 _$E286
// FUNCTION: STBC 0x0047d540 _$E285
// FUNCTION: STBC 0x0047d550 _$E290
// FUNCTION: STBC 0x0047d560 _$E289
// FUNCTION: STBC 0x0047d570 _$E294
// FUNCTION: STBC 0x0047d580 _$E293
// FUNCTION: STBC 0x0047d590 _$E298
// FUNCTION: STBC 0x0047d5a0 _$E297
// FUNCTION: STBC 0x0047d5b0 _$E129
// FUNCTION: STBC 0x0047d5c0 _$E128
// FUNCTION: STBC 0x0047d5d0 _$E302
// FUNCTION: STBC 0x0047d5e0 _$E301
// FUNCTION: STBC 0x0047d5f0 _$E134
// FUNCTION: STBC 0x0047d600 _$E133
// FUNCTION: STBC 0x0047d610 _$E316
// FUNCTION: STBC 0x0047d620 _$E315
// FUNCTION: STBC 0x0047d630 _$E320
// FUNCTION: STBC 0x0047d640 _$E319
// FUNCTION: STBC 0x0047d650 _$E324
// FUNCTION: STBC 0x0047d660 _$E323
// FUNCTION: STBC 0x0047d670 _$E328
// FUNCTION: STBC 0x0047d680 _$E327
// FUNCTION: STBC 0x0047d690 _$E143
// FUNCTION: STBC 0x0047d6a0 _$E142
// FUNCTION: STBC 0x0047d6b0 _$E332
// FUNCTION: STBC 0x0047d6c0 _$E331
// FUNCTION: STBC 0x0047d6d0 _$E336
// FUNCTION: STBC 0x0047d6e0 _$E335
// FUNCTION: STBC 0x0047d6f0 _$E340
// FUNCTION: STBC 0x0047d700 _$E339
// FUNCTION: STBC 0x0047d710 _$E149
// FUNCTION: STBC 0x0047d720 _$E148
// FUNCTION: STBC 0x0047d730 _$E154
// FUNCTION: STBC 0x0047d740 _$E153
// FUNCTION: STBC 0x0047d750 _$E164
// FUNCTION: STBC 0x0047d760 _$E163
// FUNCTION: STBC 0x0047d770 _$E344
// FUNCTION: STBC 0x0047d780 _$E343
// FUNCTION: STBC 0x0047d790 _$E169
// FUNCTION: STBC 0x0047d7a0 _$E168
// FUNCTION: STBC 0x0047d7b0 _$E348
// FUNCTION: STBC 0x0047d7c0 _$E347
// FUNCTION: STBC 0x0047d7d0 _$E352
// FUNCTION: STBC 0x0047d7e0 _$E351
// FUNCTION: STBC 0x0047d7f0 _$E174
// FUNCTION: STBC 0x0047d800 _$E173
// FUNCTION: STBC 0x0047d810 _$E356
// FUNCTION: STBC 0x0047d820 _$E355
// FUNCTION: STBC 0x0047d830 _$E159
// FUNCTION: STBC 0x0047d840 _$E158
// FUNCTION: STBC 0x0047d850 _$E360
// FUNCTION: STBC 0x0047d860 _$E359
// FUNCTION: STBC 0x0047d870 _$E364
// FUNCTION: STBC 0x0047d880 _$E363
// FUNCTION: STBC 0x0047d890 _$E179
// FUNCTION: STBC 0x0047d8a0 _$E178
// FUNCTION: STBC 0x0047d8b0 _$E184
// FUNCTION: STBC 0x0047d8c0 _$E183
// FUNCTION: STBC 0x0047d8d0 _$E368
// FUNCTION: STBC 0x0047d8e0 _$E367
// FUNCTION: STBC 0x0047d8f0 _$E372
// FUNCTION: STBC 0x0047d900 _$E371
// FUNCTION: STBC 0x0047d910 _$E376
// FUNCTION: STBC 0x0047d920 _$E375
// FUNCTION: STBC 0x0047d930 _$E380
// FUNCTION: STBC 0x0047d940 _$E379
// FUNCTION: STBC 0x0047d950 _$E384
// FUNCTION: STBC 0x0047d960 _$E383
// FUNCTION: STBC 0x0047d970 _$E388
// FUNCTION: STBC 0x0047d980 _$E387
// FUNCTION: STBC 0x0047d990 _$E392
// FUNCTION: STBC 0x0047d9a0 _$E391
// FUNCTION: STBC 0x0047d9b0 _$E396
// FUNCTION: STBC 0x0047d9c0 _$E395
// FUNCTION: STBC 0x0047d9d0 _$E189
// FUNCTION: STBC 0x0047d9e0 _$E188
// FUNCTION: STBC 0x0047d9f0 _$E400
// FUNCTION: STBC 0x0047da00 _$E399
// FUNCTION: STBC 0x0047da10 _$E194
// FUNCTION: STBC 0x0047da20 _$E193
// FUNCTION: STBC 0x0047da30 _$E199
// FUNCTION: STBC 0x0047da40 _$E198
// FUNCTION: STBC 0x0047da50 _$E404
// FUNCTION: STBC 0x0047da60 _$E403
// FUNCTION: STBC 0x0047da70 _$E409
// FUNCTION: STBC 0x0047da80 _$E408
// FUNCTION: STBC 0x0047da90 _$E413
// FUNCTION: STBC 0x0047daa0 _$E412

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x0047d4c0 _$E421
// FUNCTION: STBC 0x0047d4e0 _$E420

/*
================
FuzzyLogic::FuzzyLogic
================
*/
// FUNCTION: STBC 0x0047cd10
FuzzyLogic::FuzzyLogic( void ) {
	maxRules = 0;
	numRules = 0;
	rules = NULL;
}

/*
================
FuzzyLogic::~FuzzyLogic
================
*/
// FUNCTION: STBC 0x0047cd20
FuzzyLogic::~FuzzyLogic( void ) {
	if ( rules != NULL ) {
		delete [] rules;
	}
}

/*
================
FuzzyLogic::SetMaxRules

Makes room for the rules.
================
*/
// FUNCTION: STBC 0x0047cd30
void FuzzyLogic::SetMaxRules( int maxRules_ ) {
	maxRules = maxRules_;
	rules = new FuzzyRule[maxRules_];
}

/*
================
FuzzyLogic::AddRule

Appends a rule, and returns -1 when there is no room for it.
================
*/
// FUNCTION: STBC 0x0047cd50
int FuzzyLogic::AddRule( int setID, int resultID, float confidence ) {
	int index = -1;
	if ( numRules < maxRules ) {
		rules[numRules].setID = setID;
		rules[numRules].resultID = resultID;
		rules[numRules].confidence = confidence;
		rules[numRules].percentageInSet = 0;
		index = numRules++;
	}
	return index;
}

/*
================
FuzzyLogic::GetRule

Copies the rule with the number out: its set, its result and its
confidence; false for no such rule.
================
*/
// FUNCTION: STBC 0x0047cdb0
bool FuzzyLogic::GetRule( FuzzySet &setID, FuzzySet &resultID, float *confidence, int index ) {
	bool found = false;
	if ( index >= 0 && index < numRules ) {
		setID = rules[index].setID;
		resultID = rules[index].resultID;
		*confidence = rules[index].confidence;
		found = true;
	}
	return found;
}

/*
================
FuzzyLogic::RemoveRule

Removes the rule with the number, closing the gap; false for no such rule.
================
*/
// FUNCTION: STBC 0x0047cdf0
bool FuzzyLogic::RemoveRule( int index ) {
	bool removed = false;
	if ( index >= 0 && index < numRules ) {
		memmove( &rules[index], &rules[numRules - 1], sizeof( FuzzyRule ) );
		numRules--;
		removed = true;
	}
	return removed;
}

/*
================
FuzzyLogic::SetRuleConfidence

Changes the confidence of the rule with the number; false for no such rule.
================
*/
// FUNCTION: STBC 0x0047ce30
bool FuzzyLogic::SetRuleConfidence( int index, float confidence ) {
	bool changed = false;
	if ( index >= 0 && index < numRules ) {
		rules[index].confidence = confidence;
		changed = true;
	}
	return changed;
}

/*
================
FuzzyLogic::BreakIntoSets

How far the value lies in each of the sets the ascending boundaries
make: a tuple of one membership per boundary, two of them nonzero
between boundaries, a single 1 at or beyond the ends.
================
*/
// FUNCTION: STBC 0x0047ce60
PyObject *FuzzyLogic::BreakIntoSets( double value, PyObject *boundaries ) {
	int count = PyTuple_GET_SIZE( boundaries );
	PyObject *memberships = PyTuple_New( count );
	double lower = PyFloat_AsDouble( PyTuple_GET_ITEM( boundaries, 0 ) );
	if ( value <= lower ) {
		PyTuple_SET_ITEM( memberships, 0, PyFloat_FromDouble( 1.0 ) );
		for ( int i = 1; i < count; i++ ) {
			PyTuple_SET_ITEM( memberships, i, PyFloat_FromDouble( 0.0 ) );
		}
		return memberships;
	}
	if ( PyFloat_AsDouble( PyTuple_GET_ITEM( boundaries, count - 1 ) ) <= value ) {
		PyTuple_SET_ITEM( memberships, count - 1, PyFloat_FromDouble( 1.0 ) );
		for ( int i = 0; i < count - 1; i++ ) {
			PyTuple_SET_ITEM( memberships, i, PyFloat_FromDouble( 0.0 ) );
		}
		return memberships;
	}
	for ( int i = 1; i < count; i++ ) {
		double upper = PyFloat_AsDouble( PyTuple_GET_ITEM( boundaries, i ) );
		if ( upper > lower && value <= upper ) {
			// BUG: lower is never advanced: the fraction is measured from the
			// first boundary, not from boundary i - 1
			double fraction = ( value - lower ) / ( upper - lower );
			PyTuple_SET_ITEM( memberships, i, PyFloat_FromDouble( fraction ) );
			PyTuple_SET_ITEM( memberships, i - 1, PyFloat_FromDouble( 1.0 - fraction ) );
			for ( int j = 0; j < count; j++ ) {
				if ( j < i - 1 || j > i ) {
					PyTuple_SET_ITEM( memberships, j, PyFloat_FromDouble( 0.0 ) );
				}
			}
			return memberships;
		}
	}
	return memberships;
}

/*
================
FuzzyLogic_BreakIntoSets

The App function; SWIG's BreakIntoSets wrapper calls it too.
================
*/
// FUNCTION: STBC 0x0047d000
PyObject *FuzzyLogic_BreakIntoSets( PyObject *self, PyObject *args ) {
	double value = 0.0;
	PyObject *boundaries = NULL;
	// BUG: PyArg_ParseTuple returns 0 on failure, never -1
	if ( PyArg_ParseTuple( args, "dO", &value, &boundaries ) != -1 ) {
		return FuzzyLogic::BreakIntoSets( value, boundaries );
	}
	Py_INCREF( Py_None );
	return Py_None;
}

/*
================
FuzzyLogic::SetPercentageInSet

Sets the percentage of every rule of the set; false when there is none.
================
*/
// FUNCTION: STBC 0x0047d070
bool FuzzyLogic::SetPercentageInSet( int setID, float percentage ) {
	bool found = false;
	for ( int i = 0; i < numRules; i++ ) {
		if ( rules[i].setID == setID ) {
			rules[i].percentageInSet = percentage;
			found = true;
		}
	}
	return found;
}

/*
================
FuzzyLogic::GetResultBySet

The sum of confidence times percentage over the rules that give the set
as their result.
================
*/
// FUNCTION: STBC 0x0047d0b0
float FuzzyLogic::GetResultBySet( int resultID ) {
	float result = 0.0f;
	for ( int i = 0; i < numRules; i++ ) {
		if ( rules[i].resultID == resultID ) {
			result += rules[i].confidence * rules[i].percentageInSet;
		}
	}
	return result;
}

// The rule number of no rule.
// DATA: STBC 0x0088bd00
extern const int RULENUM_INVALID = -1;
