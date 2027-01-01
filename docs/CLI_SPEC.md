# NEXUS Package Manager CLI Specification

**Command:** `nexus`  
**Status:** Design specification; commands described here are not yet implemented unless explicitly listed by the running system.

This document defines the intended command-line interface for the native NEXUS package manager. It does not define or require Debian package support.

## Design goals

- Provide one native command for package discovery, installation, updates, removal, and cache maintenance.
- Support packages from configured NEXUS repositories and direct URLs where the command permits them.
- Make trust and integrity checks explicit. An unsafe source must never silently disable integrity verification.
- Keep package operations transactional where possible and report incomplete or failed operations clearly.
- Do not claim a package is installed, updated, or repaired until the operation has actually succeeded.

## Commands

| Command | Intended behavior |
| --- | --- |
| `nexus update` | Refresh package indexes from configured repositories. Does not upgrade installed packages. |
| `nexus upgrade` | Upgrade installed packages to available compatible versions. |
| `nexus search <query>` | Search package names, descriptions, repository metadata, or supported URL resources. |
| `nexus show <package-or-URL>` | Display package metadata or information about a supported remote resource. |
| `nexus policy <package-or-URL>` | Show source, version, repository, trust/integrity information, and the candidate selection policy. |
| `nexus install <package-or-URL> [options]` | Install a package by name or a supported direct resource URL. |
| `nexus install --reinstall <package-or-URL>` | Reinstall an already installed package. |
| `nexus remove <package>` | Remove package-managed program files while preserving configuration data. |
| `nexus purge <package>` | Remove package-managed program files and associated configuration data. |
| `nexus autoremove` | Remove automatically installed packages that are no longer required by any installed package. |
| `nexus install --fix-broken` | Attempt to repair incomplete or broken package transactions and resolve package state. |
| `nexus --fix-broken install` | Alternate spelling for the repair operation. |
| `nexus clean` | Remove downloaded package archives from the local cache. |
| `nexus autoclean` | Remove cached archives that are no longer downloadable or useful according to repository indexes. |

Commands that require repositories must report a clear error if repository indexes are unavailable or stale. Direct URL support must be limited to explicitly supported resource and package formats.

## Install options

Options may be combined where their meanings do not conflict.

| Option | Long form | Intended behavior |
| --- | --- | --- |
| `-u` | `--unsafe` | Permit attempting installation from a source that is not trusted by the configured repository policy, after a clear warning and explicit user confirmation where interactive confirmation is available. |
| `-a` | `--all` | For a supported resource page, attempt to retrieve all recognized downloadable resources from that page. This does not mean installing arbitrary page content. |
| `-s` | `--select` | For a supported resource page, list recognized downloadable resources and let the user select which one to retrieve/install. |
| `-r` | `--reinstall` | Reinstall even if the package is already present. |
| `-f` | `--fix-broken` | Run the repair procedure for broken or incomplete package state. |

### Option constraints and safety

- `--all` and `--select` are mutually exclusive.
- `--unsafe` does not disable checksum, signature, archive-integrity, or package-manifest validation.
- `--unsafe` does not make an insecure transport secure and must not be described as doing so.
- The package manager must display the source and relevant trust status before installation.
- Unrecognized or unsupported URLs must fail safely with an explanatory error; the manager must not execute downloaded content as part of discovery.
- Package removal must not delete user data outside paths owned by the package manager.

## URL handling

A URL supplied to `nexus search`, `show`, `policy`, or `install` is interpreted according to the command:

- `search`: search supported metadata or identify recognized downloadable resources.
- `show`: inspect supported package/resource metadata.
- `policy`: show source and trust policy information.
- `install`: retrieve and install only a recognized, supported package/resource format.

The `-a` and `-s` options apply only to resource pages that the downloader can parse safely. They are not a general-purpose web crawler.

## Separate network utility: curl

`curl` is a general-purpose HTTP client and remains independent of the package manager.

Examples:

```sh
curl https://example.com
curl -o archivo.txt https://example.com/file.txt
curl -I https://example.com
```

The `curl` command is not an alias for `nexus install` and must not implicitly install anything.

## Package format

NEXUS may define a native package format (proposed name: `.nxp`) with a manifest containing at least:

- package identifier and display name;
- package version;
- target architecture;
- package file list and installation paths;
- declared dependencies and version constraints;
- integrity hashes;
- publisher/signature metadata where available;
- configuration-file handling rules.

The `.nxp` name is a proposal, not a finalized compatibility commitment. The package format and trust model must be specified before implementing package installation.

**Debian `.deb` support is out of scope.** The package manager must not depend on APT or dpkg, and no Debian dependency-resolution behavior is required.

## Implementation prerequisites

The CLI must not be presented as functional until its underlying services exist. A real implementation requires:

1. persistent storage and a working filesystem/VFS;
2. a package database recording installed files, versions, sources, and transaction state;
3. a network stack with working transport and secure HTTPS/TLS support for remote repositories;
4. a downloader with integrity validation;
5. repository index parsing and version/candidate selection;
6. dependency resolution and conflict detection for the native package format;
7. safe extraction, installation, rollback, removal, and configuration preservation;
8. tests for interrupted downloads, corrupt packages, unavailable repositories, conflicting dependencies, and failed transactions.

The current early kernel does not yet provide this complete foundation. This document records the intended interface; it is not evidence that these commands or services already work.
