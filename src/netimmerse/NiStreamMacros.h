/*
===============================================================================

	NiStreamMacros.h

	The registration half of a streamable class's header: every unit that
	includes the header registers the class's loader from a static
	initializer.

	Evidence: retail carries, in every unit that includes NetImmerse headers,
	one `jmp; call NiXxx::RegisterLoader; mov [unit static], eax; ret` pair per
	streamable class whose header the unit sees, in the order the headers
	complete (a base class before the classes that include its header), each
	storing into a static of its own unit (NiObject's in 528 units).
	Gamebryo 1.1.2's NiAnimationKeyMacros.h keeps the same form for the key
	classes ("Insert in header for class": `static int
	classname##registerloaderreturn = classname::RegisterLoader()`), and
	DamageTool.exe's symbols name every unit's static so
	(_NiObjectregisterloaderreturn); the macro's own name is invented. The
	function names RegisterLoader and CreateFromStream are DamageTool.exe's
	too, which keeps them for 72 NetImmerse classes
	(?RegisterLoader@NiFlipController@@SAHXZ,
	?CreateFromStream@NiFlipController@@...).

	A class's inline members stand behind the line, but for GetRTTI and the
	few a header's comments name: the original kept them in an .inl file
	(AnimOnly.exe's asserts name niavobject.inl and NiMultiTextureProperty.inl;
	Gamebryo's NiAlphaProperty.inl and the rest). Retail and DamageTool.exe
	show the place: behind a unit's last own function a header's copies stand
	where the header defines them, GetRTTI ahead of its class's registration
	and the others behind it (SetClass's unit, 0x4164A0 and 0x416500; the
	thirteen GetDefault copies from 0x820B60 on).

===============================================================================
*/

#ifndef __NISTREAMMACROS_H__
#define __NISTREAMMACROS_H__

// Insert in the header after the class; NiImplementRegister (NiStream.h)
// defines the RegisterLoader function in the class's unit.
#define NiRegisterStream( classname ) \
	static int classname##registerloaderreturn = classname::RegisterLoader()

#endif /* !__NISTREAMMACROS_H__ */
