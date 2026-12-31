/*
===============================================================================

	GameHeaders.h

	The engine, framework and audio headers that most of the game's files read
	first, one list in one order, for the precompiled header. A file includes
	it, ends the precompiled part with `#pragma hdrstop` and goes on with the
	headers of its own.

	Evidence: retail's files with these class registrations have them, and the
	header copies among them, at places that one shared precompiled header
	gives: most of these files' header initialisers stand at retail's exact
	place with it, hardly any without. They show the order of the headers
	that register a class or stand beside one; where the others stand is
	ours. Whether the original kept the list in a header or
	wrote it out in every file, nothing shows; the file's name is invented.

===============================================================================
*/

#ifndef __GAMEHEADERS_H__
#define __GAMEHEADERS_H__

#include <iostream>

// the framework's object, event, string and stream classes, ahead of the engine
#include "TGAttrObject.h"
#include "TGAttrTable.h"
#include "TGEvent.h"
#include "TGEventHandlerObject.h"
#include "TGObject.h"
#include "TGPoolManager.h"
#include "TGStream.h"
#include "TGString.h"
#include "TGTemplatedAttrObject.h"

// the engine
#include "NiMain.h"

// the framework
#include "UtopiaApp.h"
#include "TGAckMessage.h"
#include "TGActionManager.h"
#include "TGAnimNode.h"
#include "TGApplication.h"
#include "TGBoolEvent.h"
#include "TGBootPlayerMessage.h"
#include "TGBroadcastListManager.h"
#include "TGBufferedFileStream.h"
#include "TGBufferStream.h"
#include "TGButton.h"
#include "TGButtonBase.h"
#include "TGCharEvent.h"
#include "TGColorA.h"
#include "TGConditionHandler.h"
#include "TGConfigMapping.h"
#include "TGConnectMessage.h"
#include "TGConsole.h"
#include "TGDialogWindow.h"
#include "TGDirectory.h"
#include "TGDisconnectMessage.h"
#include "TGDoNothingMessage.h"
#include "TGEventHandlerTable.h"
#include "TGEventManager.h"
#include "TGFloatEvent.h"
#include "TGFontGroup.h"
#include "TGFontManager.h"
#include "TGFrame.h"
#include "TGFrameWindow.h"
#include "TGFuzzyTriShape.h"
#include "TGGamepadEvent.h"
#include "TGGameSpyEvent.h"
#include "TGHandler.h"
#include "TGIcon.h"
#include "TGIconGroup.h"
#include "TGIconManager.h"
#include "TGIconPoly.h"
#include "TGIEvent.h"
#include "TGInputManager.h"
#include "TGIntEvent.h"
#include "TGKeyboardEvent.h"
#include "TGLinkedList.h"
#include "TGLocalizationDatabase.h"
#include "TGLocalizationManager.h"
#include "TGMessage.h"
#include "TGMessageEvent.h"
#include "TGMilesImports.h"
#include "TGModelContainer.h"
#include "TGModelManager.h"
#include "TGModelPropertyInstance.h"
#include "TGModelPropertyList.h"
#include "TGModelPropertyManager.h"
#include "TGModule.h"
#include "TGMouseEvent.h"
#include "TGMovieManager.h"
#include "TGNameChangeMessage.h"
#include "TGNetGroup.h"
#include "TGNetPlayer.h"
#include "TGNetwork.h"
#include "TGObjPtrEvent.h"
#include "TGOverlayController.h"
#include "TGOverlayManager.h"
#include "TGPane.h"
#include "TGParagraph.h"
#include "TGPhoneme.h"
#include "TGPlayerEvent.h"
#include "TGPlayerList.h"
#include "TGPointerMap.h"
#include "TGProfilingInfo.h"
#include "TGPrompt.h"
#include "TGPythonInstanceWrapper.h"
#include "TGQueue.h"
#include "TGRect.h"
#include "TGRedbookClass.h"
#include "TGRootPane.h"
#include "TGShortEvent.h"
#include "TGSocket.h"
#include "TGSortedList.h"
#include "TGSoundFile.h"
#include "TGSoundModule.h"
#include "TGStringDialog.h"
#include "TGStringEvent.h"
#include "TGStringToStringMap.h"
#include "TGSystemWrapperClass.h"
#include "TGTextButton.h"
#include "TGTimer.h"
#include "TGTimerManager.h"
#include "TGTrace.h"
#include "TGUIBatch.h"
#include "TGUIModule.h"
#include "TGUIObject.h"
#include "TGUITheme.h"
#include "TGUIThemeManager.h"
#include "TGVoidPtrEvent.h"
#include "TGWindow.h"
#include "TGWinsockNetwork.h"

// the engine's audio library
#include "NiListener.h"
#include "NiSoundSystem.h"
#include "NiSource.h"

// the framework's classes whose copies retail has behind the audio library's
#include "TGAction.h"
#include "TGAnimPosition.h"
#include "TGCondition.h"
#include "TGConditionAction.h"
#include "TGMovieAction.h"
#include "TGMusic.h"
#include "TGMusicFadeEvent.h"
#include "TGScriptAction.h"
#include "TGSequence.h"
#include "TGSoundAction.h"
#include "TGSoundManager.h"
#include "TGSoundRegion.h"
#include "TGSound.h"
#include "TGAnimAction.h"
#include "TGCreditAction.h"
#include "TGGeomUtils.h"
#include "TGMatrix3.h"
#include "TGModelProperty.h"
#include "TGModelPropertySet.h"
#include "TGPhonemeAction.h"
#include "TGPoint3.h"
#include "TGSequenceEvent.h"
#include "TGTimedAction.h"

#endif /* !__GAMEHEADERS_H__ */
