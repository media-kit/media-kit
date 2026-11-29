/// This file is a part of media_kit (https://github.com/media-kit/media-kit).
///
/// Copyright © 2021 & onwards, Hitesh Kumar Saini <saini123hitesh@gmail.com>.
/// All rights reserved.
/// Use of this source code is governed by MIT license that can be found in the LICENSE file.
import 'dart:ffi';
import 'dart:isolate';

import 'package:media_kit/generated/libmpv/bindings.dart' as generated;
import 'package:media_kit/src/player/native/core/execmem_restriction.dart';
import 'package:media_kit/src/player/native/core/initializer_isolate.dart';
import 'package:media_kit/src/player/native/core/initializer_native_callable.dart';

/// {@template initializer}
///
/// Initializer
/// -----------
/// Initializes [Pointer<mpv_handle>] & notifies about events through the supplied callback.
///
/// {@endtemplate}
class Initializer {
  /// Singleton instance.
  static Initializer? _instance;

  /// {@macro initializer}
  Initializer._(this.mpv);

  /// {@macro initializer}
  factory Initializer(generated.MPV mpv) {
    _instance ??= Initializer._(mpv);
    return _instance!;
  }

  /// Generated libmpv C API bindings.
  final generated.MPV mpv;

  /// Creates [Pointer<mpv_handle>].
  Future<Pointer<generated.mpv_handle>> create(
    Future<void> Function(Pointer<generated.mpv_event>) callback, {
    Map<String, String> options = const {},
  }) async {
    // A `NativeCallable` trampoline is deleted together with the isolate that
    // created it, but libmpv's core thread can outlive that isolate. When it
    // calls the wakeup callback afterwards, the Dart VM aborts the process with
    // "Callback invoked after it has been deleted". This happens on hot restart
    // (#1340), when the engine is destroyed while a [Player] is alive (the user
    // closing the app, Android destroying the activity: #1477), and in the
    // window between [Player.dispose] closing the callable and
    // `mpv_terminate_destroy` (#1443).
    //
    // The isolate based implementation has no native -> Dart callback: events
    // arrive as port messages, and a message to an isolate that is gone is
    // dropped. Use it for the main isolate in every build mode, not only in
    // debug mode. Other isolates (e.g. unit tests) keep the NativeCallable path.
    if (isMainIsolate()) {
      return InitializerIsolate().create(callback, options: options);
    }
    if (!isExecmemRestricted) {
      return InitializerNativeCallable(mpv).create(callback, options: options);
    } else {
      return InitializerIsolate().create(callback, options: options);
    }
  }

  /// Disposes [Pointer<mpv_handle>].
  void dispose(Pointer<generated.mpv_handle> ctx) {
    if (isMainIsolate()) {
      InitializerIsolate().dispose(mpv, ctx);
      return;
    }
    if (!isExecmemRestricted) {
      InitializerNativeCallable(mpv).dispose(ctx);
    } else {
      InitializerIsolate().dispose(mpv, ctx);
    }
  }

  bool isMainIsolate() {
    final name = Isolate.current.debugName;
    return name == 'main';
  }
}
