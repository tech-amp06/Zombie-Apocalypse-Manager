# Project Overview:
In Unix-based operating systems, the `fork()` system call is the primary mechanism for process creation. However, a significant byproduct of this mechanism is the creation of defunct (zombie) processes—terminated processes whose exit status has not yet been "reaped" by their parent via the `wait()` system call. While individual zombies consume negligible memory, a persistent "leak" in long-running parent applications can lead to PID (Process Identifier) exhaustion, effectively paralyzing the host system by preventing the creation of new processes.

# The Solution:
The Zombie Apocalypse Manager is a diagnostic and remediation utility designed to supervise the process lifecycle. The project is divided into two functional modules:

## The Infector: A controlled simulation environment that intentionally spawns various process states, including Zombies (neglected children) and Orphans (abandoned children re-parented to PID 1).

## The Manager: A system-level monitor that parses the `/proc` filesystem and process tables to identify "Negligent Parents."

# Technical Methodology:
The Manager utilizes asynchronous signal handling (intercepting SIGCHLD via sigaction) and the `waitpid()` system call with the WNOHANG flag to achieve non-blocking process cleanup. For external process monitoring, the utility implements a scanning algorithm to detect processes in the Z state and provides an interface for administrators to intervene—either by signaling the parent process to perform a cleanup or by terminating the parent to trigger kernel-level re-parenting.

# Significance:
This project provides hands-on experience with low-level systems programming, inter-process communication (IPC), and resource management. It demonstrates a practical solution to a common stability issue in server-side software architecture, mirroring the "reaper" logic used in production environments like Docker and Systemd.