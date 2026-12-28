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
// FUNCTION: STBC 0x0047d160 _$E68
// FUNCTION: STBC 0x0047d170 _$E67
// FUNCTION: STBC 0x0047d180 _$E72
// FUNCTION: STBC 0x0047d190 _$E71
// FUNCTION: STBC 0x0047d1a0 _$E76
// FUNCTION: STBC 0x0047d1b0 _$E75
// FUNCTION: STBC 0x0047d1c0 _$E80
// FUNCTION: STBC 0x0047d1d0 _$E79
// FUNCTION: STBC 0x0047d1e0 _$E84
// FUNCTION: STBC 0x0047d1f0 _$E83
// FUNCTION: STBC 0x0047d200 _$E88
// FUNCTION: STBC 0x0047d210 _$E87
// FUNCTION: STBC 0x0047d220 _$E110
// FUNCTION: STBC 0x0047d230 _$E109
// FUNCTION: STBC 0x0047d240 _$E117
// FUNCTION: STBC 0x0047d250 _$E116
// FUNCTION: STBC 0x0047d260 _$E130
// FUNCTION: STBC 0x0047d270 _$E129
// FUNCTION: STBC 0x0047d280 _$E135
// FUNCTION: STBC 0x0047d290 _$E134
// FUNCTION: STBC 0x0047d2a0 _$E142
// FUNCTION: STBC 0x0047d2b0 _$E141
// FUNCTION: STBC 0x0047d2c0 _$E146
// FUNCTION: STBC 0x0047d2d0 _$E145
// FUNCTION: STBC 0x0047d2e0 _$E150
// FUNCTION: STBC 0x0047d2f0 _$E149
// FUNCTION: STBC 0x0047d300 _$E157
// FUNCTION: STBC 0x0047d310 _$E156
// FUNCTION: STBC 0x0047d320 _$E167
// FUNCTION: STBC 0x0047d330 _$E166
// FUNCTION: STBC 0x0047d340 _$E171
// FUNCTION: STBC 0x0047d350 _$E170
// FUNCTION: STBC 0x0047d360 _$E176
// FUNCTION: STBC 0x0047d370 _$E175
// FUNCTION: STBC 0x0047d380 _$E188
// FUNCTION: STBC 0x0047d390 _$E187
// FUNCTION: STBC 0x0047d3a0 _$E192
// FUNCTION: STBC 0x0047d3b0 _$E191
// FUNCTION: STBC 0x0047d3c0 _$E196
// FUNCTION: STBC 0x0047d3d0 _$E195
// FUNCTION: STBC 0x0047d3e0 _$E203
// FUNCTION: STBC 0x0047d3f0 _$E202
// FUNCTION: STBC 0x0047d400 _$E207
// FUNCTION: STBC 0x0047d410 _$E206
// FUNCTION: STBC 0x0047d420 _$E213
// FUNCTION: STBC 0x0047d430 _$E212
// FUNCTION: STBC 0x0047d440 _$E217
// FUNCTION: STBC 0x0047d450 _$E216
// FUNCTION: STBC 0x0047d460 _$E221
// FUNCTION: STBC 0x0047d470 _$E220
// FUNCTION: STBC 0x0047d480 _$E225
// FUNCTION: STBC 0x0047d490 _$E224
// FUNCTION: STBC 0x0047d4a0 _$E229
// FUNCTION: STBC 0x0047d4b0 _$E228
// FUNCTION: STBC 0x0047d4f0 _$E233
// FUNCTION: STBC 0x0047d500 _$E232
// FUNCTION: STBC 0x0047d510 _$E237
// FUNCTION: STBC 0x0047d520 _$E236
// FUNCTION: STBC 0x0047d530 _$E241
// FUNCTION: STBC 0x0047d540 _$E240
// FUNCTION: STBC 0x0047d550 _$E245
// FUNCTION: STBC 0x0047d560 _$E244
// FUNCTION: STBC 0x0047d570 _$E249
// FUNCTION: STBC 0x0047d580 _$E248
// FUNCTION: STBC 0x0047d590 _$E253
// FUNCTION: STBC 0x0047d5a0 _$E252
// FUNCTION: STBC 0x0047d5b0 _$E258
// FUNCTION: STBC 0x0047d5c0 _$E257
// FUNCTION: STBC 0x0047d5d0 _$E262
// FUNCTION: STBC 0x0047d5e0 _$E261
// FUNCTION: STBC 0x0047d5f0 _$E267
// FUNCTION: STBC 0x0047d600 _$E266
// FUNCTION: STBC 0x0047d610 _$E271
// FUNCTION: STBC 0x0047d620 _$E270
// FUNCTION: STBC 0x0047d630 _$E275
// FUNCTION: STBC 0x0047d640 _$E274
// FUNCTION: STBC 0x0047d650 _$E279
// FUNCTION: STBC 0x0047d660 _$E278
// FUNCTION: STBC 0x0047d670 _$E283
// FUNCTION: STBC 0x0047d680 _$E282
// FUNCTION: STBC 0x0047d690 _$E288
// FUNCTION: STBC 0x0047d6a0 _$E287
// FUNCTION: STBC 0x0047d6b0 _$E292
// FUNCTION: STBC 0x0047d6c0 _$E291
// FUNCTION: STBC 0x0047d6d0 _$E296
// FUNCTION: STBC 0x0047d6e0 _$E295
// FUNCTION: STBC 0x0047d6f0 _$E300
// FUNCTION: STBC 0x0047d700 _$E299
// FUNCTION: STBC 0x0047d710 _$E306
// FUNCTION: STBC 0x0047d720 _$E305
// FUNCTION: STBC 0x0047d730 _$E311
// FUNCTION: STBC 0x0047d740 _$E310
// FUNCTION: STBC 0x0047d750 _$E316
// FUNCTION: STBC 0x0047d760 _$E315
// FUNCTION: STBC 0x0047d770 _$E320
// FUNCTION: STBC 0x0047d780 _$E319
// FUNCTION: STBC 0x0047d790 _$E325
// FUNCTION: STBC 0x0047d7a0 _$E324
// FUNCTION: STBC 0x0047d7b0 _$E329
// FUNCTION: STBC 0x0047d7c0 _$E328
// FUNCTION: STBC 0x0047d7d0 _$E333
// FUNCTION: STBC 0x0047d7e0 _$E332
// FUNCTION: STBC 0x0047d7f0 _$E338
// FUNCTION: STBC 0x0047d800 _$E337
// FUNCTION: STBC 0x0047d810 _$E342
// FUNCTION: STBC 0x0047d820 _$E341
// FUNCTION: STBC 0x0047d830 _$E347
// FUNCTION: STBC 0x0047d840 _$E346
// FUNCTION: STBC 0x0047d850 _$E351
// FUNCTION: STBC 0x0047d860 _$E350
// FUNCTION: STBC 0x0047d870 _$E355
// FUNCTION: STBC 0x0047d880 _$E354
// FUNCTION: STBC 0x0047d890 _$E360
// FUNCTION: STBC 0x0047d8a0 _$E359
// FUNCTION: STBC 0x0047d8b0 _$E365
// FUNCTION: STBC 0x0047d8c0 _$E364
// FUNCTION: STBC 0x0047d8d0 _$E369
// FUNCTION: STBC 0x0047d8e0 _$E368
// FUNCTION: STBC 0x0047d8f0 _$E373
// FUNCTION: STBC 0x0047d900 _$E372
// FUNCTION: STBC 0x0047d910 _$E377
// FUNCTION: STBC 0x0047d920 _$E376
// FUNCTION: STBC 0x0047d930 _$E381
// FUNCTION: STBC 0x0047d940 _$E380
// FUNCTION: STBC 0x0047d950 _$E385
// FUNCTION: STBC 0x0047d960 _$E384
// FUNCTION: STBC 0x0047d970 _$E389
// FUNCTION: STBC 0x0047d980 _$E388
// FUNCTION: STBC 0x0047d990 _$E393
// FUNCTION: STBC 0x0047d9a0 _$E392
// FUNCTION: STBC 0x0047d9b0 _$E397
// FUNCTION: STBC 0x0047d9c0 _$E396
// FUNCTION: STBC 0x0047d9d0 _$E402
// FUNCTION: STBC 0x0047d9e0 _$E401
// FUNCTION: STBC 0x0047d9f0 _$E406
// FUNCTION: STBC 0x0047da00 _$E405
// FUNCTION: STBC 0x0047da10 _$E411
// FUNCTION: STBC 0x0047da20 _$E410
// FUNCTION: STBC 0x0047da30 _$E416
// FUNCTION: STBC 0x0047da40 _$E415
// FUNCTION: STBC 0x0047da50 _$E420
// FUNCTION: STBC 0x0047da60 _$E419
// FUNCTION: STBC 0x0047da70 _$E425
// FUNCTION: STBC 0x0047da80 _$E424
// FUNCTION: STBC 0x0047da90 _$E429
// FUNCTION: STBC 0x0047daa0 _$E428

// The locale-id pair: std::ctype<unsigned short>::id's guard byte and its exit-time registration.
// FUNCTION: STBC 0x0047d4c0 _$E437
// FUNCTION: STBC 0x0047d4e0 _$E436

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
