#!/usr/bin/env python3

import os
import subprocess
import sys
import time


def main(argv):
    now = time.time_ns()
    if 'START' in os.environ:
        delay = (now - int(os.environ['START'])) / 1e9
        print(f'start {delay:.6f} secs')
        return 0

    env = os.environ.copy()
    env['START'] = format(now, 'd')

    try:
        with subprocess.Popen(argv, env=env) as proc:
            spawn = time.time_ns()
            delay = (spawn - now) / 1e9
            print(f'spawn {delay:.6f} secs')
            proc.wait()
            ret = proc.returncode

        end = time.time_ns()
        total = (end - now) / 1e9
        print(f'total {total:.6f} secs')
        return ret
    except Exception as e:
        print('subprocess.Popen() failed: ', e, file=sys.stderr)
        return 1


if __name__ == '__main__':
    main(sys.argv[1:])
