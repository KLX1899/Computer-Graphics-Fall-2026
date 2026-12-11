import importlib.util
import pathlib
import tempfile
import unittest
from unittest.mock import patch
from types import SimpleNamespace

spec = importlib.util.spec_from_file_location('citylab', pathlib.Path(__file__).parents[1] / 'tools/citylab.py')
citylab = importlib.util.module_from_spec(spec)
spec.loader.exec_module(citylab)

class AudioRunTests(unittest.TestCase):
    def test_audio_builds_enabled_and_enters_plot(self):
        args = citylab.split_run(['team05', '--audio', '--time', '21'])
        with patch.object(citylab, 'build') as build, patch.object(citylab, 'launch', return_value=SimpleNamespace(returncode=0)) as launch:
            self.assertEqual(citylab.cmd_run(args), 0)
        self.assertTrue(build.call_args.kwargs['audio'])
        command = launch.call_args.args[0]
        self.assertIn('--walk', command)
        self.assertIn('--enter-plot', command)
        self.assertNotIn('--audio', command)

    def test_explicit_camera_is_preserved(self):
        args = citylab.split_run(['team05', '--audio', '--orbit'])
        with patch.object(citylab, 'build'), patch.object(citylab, 'launch', return_value=SimpleNamespace(returncode=0)) as launch:
            citylab.cmd_run(args)
        self.assertNotIn('--enter-plot', launch.call_args.args[0])

    def test_no_build_cannot_silently_run_disabled_audio(self):
        args = citylab.split_run(['team05', '--audio', '--no-build'])
        with tempfile.TemporaryDirectory() as folder, patch.object(citylab, 'BUILD', pathlib.Path(folder)):
            pathlib.Path(folder, 'CMakeCache.txt').write_text('CITYLAB_AUDIO:BOOL=OFF\n')
            with self.assertRaises(citylab.Failure):
                citylab.cmd_run(args)

if __name__ == '__main__':
    unittest.main()
