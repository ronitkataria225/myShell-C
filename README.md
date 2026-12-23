# myShell-C
A custom shell made in C.

**Functionalities:**
- REPL
- Builtin commands : "echo", "type", "exit", "pwd", "cd"
- Running executable files
- Quotes and backslash 
- Redirect and append : standard output & standard error
- `<TAB>` completions : commands, files and directories
- History access up to the last 10 commands

## How to setup

Download all the files and run: 

- Ubuntu / Debian:
```
sudo apt update
sudo apt install libreadline-dev
make
```
- Fedora / RHEL / CentOS / AlmaLinux:

```
sudo dnf install readline-devel
```

**NOTE: Ignore the "Isuue with r_history: No such file or directory" warning on the initial run. Once you write your first command, a 'history.txt' file will be created, thus resolving the error.**

## Brief Demonstration
https://github.com/user-attachments/assets/8f748a3d-17b4-4822-a6c2-e601cfc81d90

OS: Debian GNU/Linux 12 (bookworm) 

Should work on other distros as well

## General Workflow
- User Input(main.c)
- Make Tokens(lexer.c)
- Identify type of Token(parser.c)
- Exceute builtin commands **OR** external executables(bundles.c) 
- Restore STDOUT **AND** STDERR
- Exit Shell
- Clean input Buffer

## Detailed Workflow

### lexer.c
There are 3 primary states
1. Outside Quotes
2. Single Quotes
3. Double Quotes

All '\' outside quotes leads to ignoring the character just right to '\'. For example, '\$' would result in printing only the '$' character. (Ignore the single quotes in this example, it's not part of the output)

All '\' inside double quotes is put into effect for certain reserved characters such as $, ", ` .

Every space outside quotes results in a token. Every space inside quotes is ignored and becomes a part of the token.

Every closing (i.e even iteration) " OR ' for that string context leads to a token generation

Each token gets pushed onto the list of tokens in cmd's char* args list.

The list of tokens will end with a NULL token.

### parser.c

'>' OR '1>' token will redirect stdout to the file mentioned right after the token and will rewrite it

'>>' OR '1>>' token will redirect stdout to the file mentioned right after the token and will append it

'2>' token will redirect stdout to the file mentioned right after the token and will rewrite it

'2>>' token will redirect stdout to the file mentioned right after the token and will append it

### builtins.c

Estabilishes builtins commands:

- echo
- pwd: print present working directory
- cd: change directory
- ~: HOME directory
- exit: exit the shell
- type: print type of command, builtin/executable (with path)

### executor.c

Executables provided by Linux

Search all the directories of $PATH variable and whether the file is an executable

Store the file path

int redirect(struct command cmd) will set the stdout_file and stderr_file accordingly by checking the redirect code

## Other Features

### <TAB> Completions

The readline library uses a list of hard coded builtins and a list of all the executables obtained at every run of the program using the completion.c 

completion.c scans the files in $PATH and appends their name to a list if the file is an executable

### History

The readline library helps in maintaining a list of the last 10 commands used. All the 10 commands are stored in a 'history.txt' file, creating a persistent history, accessible across multiple runs of the shell.

