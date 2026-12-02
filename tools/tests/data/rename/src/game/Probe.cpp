#include "Probe.h"

Probe::Probe( void ) {
	unknown10 = 0;
	unknown14 = 0.0f;
	unknown18 = &Probe::Unknown401000;
	unknown20 = &Probe::Dispatch;
	mode = unknownMode1;
}

Probe::~Probe( void ) {
}

void Probe::Step( float dt ) {
	float scale = dt * 2.0f;
	unknown14 = unknown14 + scale * unknown14;
	unknown10 = unknown10 * 2 + unknown10;
	if ( mode == unknownMode1 ) {
		mode = MODE_IDLE;
	}
	float twice = scale * unknown14;
	unknown14 = twice;
	unknown14 += dt & unknown10;
	unknown10++;
}

int Probe::Mix( int a ) {
	int b = a * unknown10;
	b = b & unknown10;
	return b + unknown10;
}

void Probe::Unknown401000( int value ) {
	unknown10 = value;
}

void Probe::Dispatch( int value ) {
	( this->*unknown18 )( value );
	ProbeHandler h = &Probe::Unknown401000;
	( this->*h )( value );
	( this->*unknown20 )( value );
	if ( unknown18 == &Probe::Unknown401000 ) {
		unknown10 = Probe::unknownMode1;
	}
}

int UseProbe( Probe *probe, Other *other ) {
	( probe->*( probe->unknown18 ) )( 1 );
	( probe->*probe->unknown20 )( 2 );
	return probe->unknown10 + other->unknown10 + ( probe->mode == Probe::unknownMode1 );
}

int Holder::Use( Other *other ) {
	ProbeBag *local = list;
	float level = bag.Get( "a" )->unknown14 + list->Get( 2 )->unknown14;
	return local->Get( 3 )->count + other->Get( 4 ) + (int)level;
}
