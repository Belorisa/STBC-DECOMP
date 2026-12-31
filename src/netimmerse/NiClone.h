/*
===============================================================================

	NiClone.h

	The cloning half of an NiObject class's declaration.

	Evidence: the header's and the macro's names, its place behind the RTTI's
	and the two functions it declares are Gamebryo 1.1.2's (NiClone.h,
	NiDeclareClone, whose functions take an NiCloningProcess besides); the
	names CreateClone and CopyMembers are retail's own classes'.
	Gamebryo's macro has no function body, but here something with a body
	that needs the class's vtable stood in the same place: retail's units keep
	the scalar deleting destructor right behind GetRTTI and before the
	LinkRecord class's copies (NiVisController 0x7B6C10, 0x7B6C20, 0x7B6C40;
	NiAVObject 0x7DDF90, 0x7DDFA0), where only such a body puts it. The copy
	constructor below is (invented): no build or source shows that body. It
	is modelled on NiDynamicEffectState's (Gamebryo 1.2.2,
	NiDynamicEffectState.h).

===============================================================================
*/

#ifndef __NICLONE_H__
#define __NICLONE_H__

// Insert in the class behind GetRTTI. It leaves the access at protected.
#define NiDeclareClone( classname ) \
	public: \
		virtual NiObject *	CreateClone(); \
	protected: \
							classname( const classname & ) {} \
		void				CopyMembers( classname *dest )

#endif /* !__NICLONE_H__ */
