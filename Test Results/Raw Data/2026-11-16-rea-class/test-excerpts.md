# Selected direct reports and classroom decisions

These excerpts are from the user turns in the supplied export. Shell prompts and surrounding formatting are omitted; they are historical evidence, not commands to execute now.

## November 15, 20:15:50: rejected active Node

```text
REA requires Node.js 22.x (>=22.23.4), 24.x (>=24.22.1), 26.12.1+; this process runs Node.js 22.22.3. Install a supported release, then retry.
v22.22.3
/Users/pmartin/.local/bin/node
```

## November 15, 20:17:10: Homebrew's installed version and refusal

```text
/opt/homebrew/Cellar/node/26.13.1_2/bin/node
Error: Refusing to uninstall /opt/homebrew/Cellar/node/26.13.1_2
because it is required by marp-cli, which is currently installed.
```

The same supplied turn showed removal of Node 24. It did not show force-removal of Node 26.

## November 15, 20:19:12: selected executable checks

```text
/opt/homebrew/bin/node --version
v26.13.1
/opt/homebrew/bin/npx --version
11.20.0
```

The accompanying installer output reported completion of the Hopper provider, LM Studio registration, and REA skill. It ended by requesting Hopper initialization and `rea doctor`. The fuller setup plan used an absolute Homebrew Node path for MCP.

## November 15: provider choice and failure report

20:19:38:

> Why is it using hopper?  I want Ghidra

20:27:25:

> Okay let's use hopper for now.

20:30:31:

> I got an error at first that the number of tokens is greater than the context length.  How does REA handle context length

## November 16: classroom requirements

09:21:03:

> There will not be any hopper in this installation.  We want to use the ghidra install instead.  So please add that.
>
> The plan is to split the class into teams.  And have each team set this up while I walk through

09:22:47:

> Some students will be on Windows.  Some on Mac.  I need instructions for both.  There is no deliverable.  This is not graded.  This is going to be a very cool demo for them since we're near the end of the semester

09:54:49:

> is this doable in 1.25 hours?

09:57:39:

> I'm planning to split them up into teams so that the fastest computers can make progress

09:58:27:

> I can just put my model download on a thumb drive

10:17:09:

> Can we run without ghidra?  If so I'll move that to the end of the class

## November 18: setup follow-up

21:48:33:

> I'm going to provide the instructions as a summary for the students that didn't finish.  Also tell the students how to connect REA to Ghidra on Windows and Mac.  And then give them an example they can run on their own system without any external software and without compiling anything
