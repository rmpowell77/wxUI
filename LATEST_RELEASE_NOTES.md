# wxUI release notes for v0.4.3

Bugs addressed in this release:

* [#356](../../issues/356) deprecate Generic and Wrapper taking "raw" window
* [#366](../../issues/366) We should use wxWindow::NewControlId() to allocate new IDs in menu and other places
* [#380](../../issues/380) MSVC and modules encounter a compile error when the hand-rolled noarg_callable_impl is used instead of std::is_invocable_v


Other changes:

* [#359](../../issues/359) fitTo should return the thing we just fit to
* [#363](../../issues/363) We should have a StdDialogButtons to make easy and correct to have standard dialog buttons
* [#361](../../issues/361) Need wxScrolled for scrollable windows with child controls
* [#377](../../issues/377) We should have a wxTreeListCtrl controller

