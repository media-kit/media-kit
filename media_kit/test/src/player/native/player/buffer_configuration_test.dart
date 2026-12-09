import 'package:media_kit/media_kit.dart';
import 'package:test/test.dart';

void main() {
  test('the back buffer defaults to 32 MiB independently of bufferSize', () {
    const configuration = PlayerConfiguration(bufferSize: 1024 * 1024);
    expect(configuration.backBufferSize, 32 * 1024 * 1024);
  });

  test('native player applies independent buffer limits and HLS options',
      () async {
    MediaKit.ensureInitialized();
    NativePlayer.test = true;
    const configuration = PlayerConfiguration(
      bufferSize: 8 * 1024 * 1024,
      backBufferSize: 2 * 1024 * 1024,
    );
    final player = Player(configuration: configuration);
    addTearDown(player.dispose);
    final native = player.platform! as NativePlayer;
    await native.waitForPlayerInitialization;

    expect(await native.getProperty('cache-on-disk'), 'no');
    expect(await native.getProperty('demuxer-max-bytes'),
        '${configuration.bufferSize}');
    expect(await native.getProperty('demuxer-max-back-bytes'),
        '${configuration.backBufferSize}');
    expect(await native.getProperty('demuxer-lavf-o'),
        contains('extension_picky=0'));
  });
}
