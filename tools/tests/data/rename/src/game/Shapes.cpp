#include "Shapes.h"

struct Opaque;
Opaque *MakeOpaque( void );

// FUNCTION: STBC 0x00401000 ?VirtualSlot02@Shape@@UAEHXZ
int Shape::VirtualSlot02( void ) {
	return unknown1C + 1;
}

// FUNCTION: STBC 0x00401010
void Shape::SetSize( int size ) {
	unknown1C = size;
	next = 0;
}

// FUNCTION: STBC 0x00401020
int Shape::Scale( int factor, int unknown1C ) {
	return unknown1C * factor;
}

// FUNCTION: STBC 0x00401030 ?CountShapes@Shape@@SAHXZ
int Shape::CountShapes( void ) {
	return 0;
}

// FUNCTION: STBC 0x00401040 ?VirtualSlot02@Circle@@UAEHXZ
int Circle::VirtualSlot02( void ) {
	int unknown1C = 3;
	return unknown1C + Shape::VirtualSlot02();
}

// FUNCTION: STBC 0x00401050 ?VirtualSlot02@Sound@@UAEHXZ
int Sound::VirtualSlot02( void ) {
	return unknown1C;
}

// FUNCTION: STBC 0x00401060
void Sound::Play( int volume ) {
	unknown1C = volume;
}

// FUNCTION: STBC 0x00401070
int Measure( Shape *shape, Sound *sound, Square *square ) {
	Circle *circle = (Circle *)shape->next;
	const char *label = "unknown1C VirtualSlot02";
	int total = shape->unknown1C + sound->unknown1C + square->unknown1C;
	total += circle->VirtualSlot02() + shape->next->unknown1C;
	total += ( (Shape *)circle )->unknown1C + ( new Circle )->unknown1C;
	total += sound->VirtualSlot02() + shape->VirtualSlot02();
	total += MakeOpaque()->unknown1C;
	return total + label[0];
}
