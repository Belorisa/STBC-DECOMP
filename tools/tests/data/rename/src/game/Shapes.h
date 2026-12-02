// A fixture for tools/tests/test_rename.py: a small hierarchy with shared member names.
#ifndef SHAPES_H
#define SHAPES_H

class Shape {
public:
	Shape( void ) : unknown1C( 0 ) {}
	virtual			~Shape( void );
	virtual int		VirtualSlot02( void );		// Shape::VirtualSlot02 draws the shape
	int				GetSize( void ) { return unknown1C; }
	void			SetSize( int size );
	int				Scale( int factor, int unknown1C );
	static int		CountShapes( void );

	int				unknown1C;
	Shape *			next;
};

class Circle : public Shape {
public:
	virtual int		VirtualSlot02( void );
	int				Radius( void ) { return this->unknown1C / 2; }
};

class Square : public Shape {
public:
	int				unknown1C;					// a shadow: its own member
	int				Side( void ) { return unknown1C; }
};

class Sound {
public:
	virtual int		VirtualSlot02( void );
	int				unknown1C;
	void			Play( int volume );
};

#endif
