#pragma once

#include "UXTest.h"

class TestMainWindow : public UXTest
{
  Q_OBJECT;
private slots:
  //! A window with process isolation on must still produce geometry -- from its worker process
  //! rather than its own thread, but by the same route and into the same place.
  void checkIsolatedRenderProducesGeometry();
  //! And a preview under isolation must come back as a product list the window can composite.
  void checkIsolatedPreviewProducesProducts();
  void checkIsolatedPreviewWithCustomizerParameterSucceeds();
  void checkIsolatedPreviewUsesGuiColorScheme();
  void checkIsolatedRenderTagsSchemeColors();
  void checkUntouchedCustomizerDoesNotOverrideEditedText();
  void checkIsolatedRenderUsesCommandLineDefinitions();
  void checkF5DuringAnInFlightPreviewShowsTheEditedModel();
  void checkIdenticalPreviewRequestIsNotRepeated();
  void checkIsolatedWindowsPreviewConcurrently();
  //! Auto-reload previews by its own continuation, which must reach the worker too.
  void checkIsolatedAutoReloadPreviewUsesWorker();
  //! And what the worker renders must be what the Customizer says, not the document's defaults.
  void checkIsolatedRenderUsesCustomizerValues();
  //! And a window whose worker cannot start must fall back rather than be left unable to render.
  void checkAWindowWhoseWorkerCannotStartStillRenders();
  //! A worker that dies under its window -- crash, OOM kill, or a cancel escalating to a kill --
  //! must be replaced by the next request rather than leaving the window permanently unable to
  //! compute, and the editor's text must survive the crash untouched.
  void checkCrashedWorkerRespawns();
  //! An isolated window's busy state must be its own: another window's in-process render, which
  //! holds the application-wide lock for its whole synchronous duration, must not block this
  //! window's worker request from starting or finishing.
  void checkIsolatedWindowIsIndependentOfInProcessWindow();
  //! Cancelling an isolated preview must release this window's lock -- not just kill the worker --
  //! or the window is stuck reporting itself busy forever after a Stop.
  void checkCancelReleasesIsolatedWindowLock();
  void checkInProcessPreviewProducesProducts();
  void checkOpenTabPropagateToWindow();
  void checkEditorEnhancementsFeatureFlag();
  void checkKeywordCompletionRemainsAvailable();
  void checkCallableCompletionAddsStructure();
  void checkUserModuleCompletionAddsStructure();
  void checkCompletionReusesExistingPunctuation();
  void checkCompletionFiltersByGrammarContext();
  void checkNamedParameterCompletion();
  void checkCompletionIsCaseInsensitive();
  void checkCompletionRanking();
  void checkUsedLibrarySymbolsAreOffered();
  void checkArgumentShapeCompletion();
  void checkSnippetFieldTraversal();
  void checkCaretAndTerminatorFromRealUse();
  void checkTypingOpensTheCompletionList();
  void checkEditorEnhancementsFlagNotLeaked();
  void checkReturnInsideBracesUsesKandRIndentation();
  void checkSaveToShouldUpdateWindowTitle();
  void checkAdvancedExportActionAvailable();
  void checkChangingColorSchemeRecolorsPreparedPreview();
  void checkCachedPreviewDistinguishesMaterialFromUncoloredGeometry();
  void checkChangingColorSchemeRecolorsThrownTogether();
  void checkChangingColorSchemeRecolorsRender();
  //! A repeat preview of an unchanged model with more products than the old fixed cap builds nothing.
  void checkRepeatPreviewOfManyProductsReusesCachedBuffers();
  void checkClosingWindowDoesNotUseFreedMembers();
  //! Editing earlier code renumbers a node whose geometry, and so its cached buffers, are reused;
  //! picking it must report the new node index, not the one baked in when the buffers were built.
  void checkPickAfterEditSelectsTheRenumberedNode();
  //! Destroying a view releases every buffer built in its GL context.
  void checkDestroyingAViewReleasesItsBuffers();
  //! Destroying an offscreen (PNG export) view releases every buffer built in its GL context.
  void checkDestroyingAnOffscreenViewReleasesItsBuffers();

private:
  //! Previews the editor's text, waits for the compile, then paints the main view.
  void previewAndPaint();
};
