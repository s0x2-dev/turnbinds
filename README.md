<h1 align="center"><img src="https://user-images.githubusercontent.com/16616463/182579363-4bce6231-b03d-40fb-859e-2b49b4929c15.png" width="24" height="23"> turnbinds</h1>

<p align="center">
<img src="https://github.com/user-attachments/assets/fb9c403f-cd3b-412d-911d-9a3a7ade4b8a">
</p>

Provides external turnbinds (`+left/+right`) with customizable yawspeed for movement game modes in Source games.

This program aims to fill the gap created by Valve disabling access to the `cl_yawspeed`, `cl_anglespeedkey` convars in the most recent versions of Counter-Strike (CS:GO, CS2), forcing useless unchangable defaults.

These convars, which control the turning speed for the `+left/+right` commands, are essential for movement game modes like surf.

- [Usage](#usage)
- [Anti-cheat software](#anti-cheat-software)
- [Development](#development)

## Usage

[Download the Windows x64 release](https://github.com/s0x2-dev/turnbinds/releases/latest), extract the ZIP, and run `turnbinds.exe`.

Settings are stored in `<exe-name>.ini`. By default, turn keys are active only when CS:GO Legacy (`csgo.exe`) has focus and the cursor is hidden. For other Source games, set `legacy_only=0` in the existing settings section while the program is closed.

### Basic controls

- **Esc/CTRL+C** - quit
- **Up/down arrows** - navigate
- **Return** - rebind key/edit variable
- **Left/right arrows** - cycle between values/switch on/off

### Variables

- *cl_yawspeed* - The desired turning speed
- *sensitivity* - Should match your in-game `sensitivity` value
- *cl_anglespeedkey* - The factor by which *cl_yawspeed* is scaled while holding down the *+speed* key
- *m_yaw* - Should match your in-game `m_yaw` value

Each of these can have multiple values (space-delimited), which are cycleable while in-game by pressing the *cycle* key (less useful for *m_yaw*).

You can use this program in a number of different ways,
- cycle between multiple *cl_yawspeed* values while using *cl_anglespeedkey* as a constant "slowdown" factor (the more common approach)
- have a single sensible *cl_yawspeed* and cycle between multiple *cl_anglespeedkey* values
- cycle both *cl_yawspeed* and *cl_anglespeedkey*

<blockquote>

<p>Optionally, you'd might want to cycle between <i>sensitivity</i> values (increasing both <i>cl_yawspeed</i> and <i>sensitivity</i> for sharper turns).</p>
<p>In this case, the program's <i>sensitivity</i> and the in-game <code>sensitivity</code> need to be kept in sync. This is because the program is external to the game and cannot control your in-game <code>sensitivity</code> - <i>sensitivity</i> values in the program are only used to calculate the correct turning speed.</p>
<p>You'd want to bind your <i>cycle</i> key in-game to cycle between your <i>sensitivity</i> values, and make sure the in-game <code>sensitivity</code> and the program's current <i>sensitivity</i> value are the same.</p>

<p>
So, for this config:
<pre>
cycle             : X1 Mouse Button
cl_yawspeed       : 120 <i>[210]</i> 300
sensitivity       : 1.0 <i>[2.0]</i> 3.0
</pre>
</p>

<p>
Run the following in-game commands:
<pre>
bind MOUSE4 "toggle sensitivity 1.0 2.0 3.0"
sensitivity 2.0
</pre>
</p>

</blockquote>

### Developer settings

Navigate down until the selector is hidden and press **Return** to enter developer mode.

- *rate* (default 1000) - maximum number of simulated mouse inputs per second, lower values decrease CPU usage in favor of turn smoothness
- *sleep* (default 3500) - main loop sleep duration (measured in 100ns units, 3500 = 0.35ms), higher values decrease input polling rate and overall CPU usage

While enabled but not turning, the loop waits at least 4 ms between key polls to reduce CPU use. This can delay detection of the first press; during a turn, the minimum requested wait is one *rate* interval, capped at 4 ms. A larger configured *sleep* takes precedence. If frame times worsen only while holding a turn key, try *rate* 500 and *sleep* 10000 (1 ms) and compare smoothness.

For an FPS comparison, close the running instance and start `turnbinds.exe --dry-run`. The `[dry run]` window runs the same polling and turn calculations with mouse output suppressed. Compare against ordinary startup using the same settings, key holds, mouse movement and scene.

## Anti-cheat software

The program does not patch or inject anything into the game.

Apart from simulating mouse input, it doesn't really do anything suspicious.

It would be fair to say it's as VAC bannable as an AutoHotkey script.

Standalone anti-cheat software (FACEIT AC, ...) can easily detect mouse movement simulation, and either prevent it or completely prevent the program from running.

## Development

To build into `./build`:

```docker build . -o ./build --progress=plain```
