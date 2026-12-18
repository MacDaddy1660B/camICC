#!/usr/bin/env python3

"""
"""

import asyncio

import click
import clu
import dcam


dcam.Dcamapi.init()
dev = dcam.Dcam(dcam.Dcamapi.get_devicecount()-1)
dev.dev_open()

@clu.command_parser.command()
@click.argument('NAME', type=str)
def say_hello(command, name):
    command.write('i', text=f"Hi {name}!")
    command.finish()

@clu.command_parser.command()
@click.argument('CAMERA_ARG', type=str)
def camera(command, camera_arg):
    command.write('i', text=f"Executing {command} {camera_arg}")
    
    if camera_arg.upper() == 'INFO':
        for s in dcam.DCAM_IDSTR.__dict__:
            if not s.startswith('_') and s.isupper():
                devStr = dev.dev_getstring(dcam.DCAM_IDSTR.__dict__[s])
                command.write('i', text=f"{s}={dev.dev_getstring(dcam.DCAM_IDSTR.__dict__[s]) or 'Unknown'}")
    print()
    command.finish()


async def main(loop):
    """
    """
    soonercam_actor = clu.LegacyActor(
            'soonercam_actor',
            'localhost',
            9999,
            )
    await soonercam_actor.start()


if __name__=='__main__':
    """
    """

    loop = asyncio.get_event_loop()
    loop.create_task(main(loop))
    loop.run_forever()
    
    dev.dev_close()
    dcam.Dcamapi.uninit()
