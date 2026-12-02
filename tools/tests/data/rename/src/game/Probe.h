#ifndef PROBE_H
#define PROBE_H

class Probe;
typedef void ( Probe::*ProbeHandler )( int value );

class Probe {
public:
	enum probeMode_t {
		MODE_IDLE,
		unknownMode1,
		MODE_LAST
	};

	Probe( void );
	virtual ~Probe( void );

	void			Step( float dt );
	int				Mix( int a );
	void			Unknown401000( int value );
	void			Dispatch( int value );

	int				unknown10;
	float			unknown14;
	ProbeHandler	unknown18;		// the handler Dispatch calls
	void			( Probe::*unknown20 )( int value );	// declared in place
	probeMode_t		mode;
};

class Other {
public:
	int				unknown10;
	int				Get( int key );
};

template <class T, class KEY>
class Bag {
public:
	T *				Get( KEY key );
	int				count;
};

typedef Bag<Probe, long>	ProbeBag;

class Holder {
public:
	Bag<Probe, char *>	bag;
	ProbeBag *		list;
	int				Use( Other *other );
};

#endif
