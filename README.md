# O'Reilly XLIB Programming Manual Archive

A comprehensive archive of O'Reilly publishing examples, documentation, and code scraped from the FTP server at `ftp.st.ryukoku.ac.jp/pub/published/oreilly`. This collection focuses on the XLIB Programming Manual but encompasses a wide range of programming topics from O'Reilly's catalog.

![XLIB-Programming-Manual Architecture](docs/architecture.svg)

<details>
<summary>Technical Architecture &amp; Audit Flowchart (Mermaid)</summary>

```mermaid
flowchart TB
    subgraph Entry["1. Entry & Interface (Java/PostScript)"]
        UI["sysdep.c, sysdep.c"]
    end
    subgraph Core["2. Audited Code Modules"]
        Logic["organized_files, docs"]
    end
    subgraph Data["3. State, Assets & Integrations"]
        Store["Redis"]
        Audit["[AUDIT] No CI/CD workflow (.github/workflows)"]
    end
    UI -->|"Invokes / Events"| Logic
    Logic -->|"Reads / Writes"| Store
    Logic -.->|"Audit Finding"| Audit
```

</details>

## 📚 Overview

This repository contains **19,040 files** organized by type and content category, serving as an educational resource and historical archive of programming examples from O'Reilly books published in the late 1990s and early 2000s.

**Source:** ftp.st.ryukoku.ac.jp/pub/published/oreilly/XLIB-Programming-Manual  
**Organization Status:** Pre-organized into categorized directories  
**Total Files:** 19,040 items

## 📁 Directory Structure

The archive is organized into the following categories in the `organized_files/` directory:

### `binaries_build_artifacts/` (226 items)
Compiled executables, Java class files, JAR archives, and build scripts.
- Java `.class` files from various examples
- Windows/DOS executables for CJKV character processing tools
- JAR files (Swing, Java Threads)
- Build scripts (`.bat`, `.sh` files)

### `code_scripts_markup/` (1,403 items)
Source code in multiple programming languages and markup files.
- **Java:** 2D graphics, AWT, Swing, cryptography, threads, EJB, JDBC, networking
- **C/C++:** Practical C++ Programming examples, system programming
- **Perl:** Advanced Perl, CGI programming, learning examples
- **Python:** Examples and tutorials
- **SQL:** Oracle PL/SQL scripts and examples
- **Shell Scripts:** Bash, csh scripts for automation
- **HTML:** Index files maintaining original FTP directory structure

### `documents_text_help/` (325 items)
Documentation, README files, errata, and reference materials.
- README files for each book/section
- Errata documents
- FAQ files (especially for CJKV processing)
- RFC documents for character encoding standards
- Unicode mapping tables
- Technical documentation

### `images_fonts/` (38 items)
Images and font files.
- JPEG/PNG images for Java examples
- Adobe Font Metrics (`.afm`) files for Asian fonts
- GIFs and bitmaps
- Book cover images

### `misc_no_extension/` (295 items)
Files without file extensions.

### `misc_other_files/` (1,147 items)
Various file types not fitting other categories.

### `other_archives/` (4,173 items)
Archive files and their contents.
- Macintosh self-extracting archives (`.sea`)
- StuffIt archives (`.sit`)
- LZH archives (`.lzh`, `.lzh`)
- ARC archives (`.arc`)
- Platform-specific archives

### `pdfs/` (21 items)
PDF documents, primarily CJKV/Unicode related papers and academic publications.

### `zip_contents/` (11,411 items)
Extracted contents from ZIP archives, organized by book and topic.

## 🎯 Content Categories

### Programming Languages
- **Java:** 
  - 2D graphics rendering and animation
  - AWT and Swing GUI components
  - Cryptography (authentication, key management)
  - Threading and concurrency
  - Enterprise Java Beans (EJB)
  - JDBC database connectivity
  - Networking examples

- **Perl:**
  - Learning Perl examples
  - Advanced Perl programming
  - Perl Cookbook examples
  - CGI programming
  - Tk/Tcl GUI examples

- **Python:**
  - Database examples
  - Data structures
  - GUI programming
  - SWIG examples

- **C/C++:**
  - Practical C++ Programming
  - Embedded C examples
  - System programming
  - Cross-platform examples

- **JavaScript:**
  - Client-side examples
  - DHTML examples

### Database
- **Oracle:**
  - PL/SQL code examples
  - Database tuning scripts
  - Performance monitoring queries
  - Design patterns
  - Power Objects examples
  - SQL*Plus scripts

### System Programming
- **Linux:** Device drivers, multimedia programming
- **Unix/POSIX:** System programming, administration
- **Windows:** VBScript, ASP, registry programming, Office automation
- **X Window System:** Xlib, Motif, Xt, Xview, PEXlib, PHIGS

### Specialized Topics
- **CJKV/Unicode:** Chinese-Japanese-Korean-Vietnamese character processing
  - Character encoding conversion utilities (EUC, JIS, Shift-JIS)
  - Unicode mapping tables
  - Font metrics files for Asian fonts
  - Platform-specific tools (DOS, OS/2, Windows, VMS, Mac)
  
- **DCE:** Distributed Computing Environment examples
- **RPC:** Remote Procedure Call examples
- **Security:** Cryptography, network security
- **Y2K:** Year 2000 compliance tools

## 🔧 Key Utilities and Tools

### CJKV Character Processing Tools
- Character encoding conversion utilities
- Unicode mapping tables
- Font metrics files
- Platform-specific executables for DOS, OS/2, Windows, VMS

### Java Examples
- Animation components with double-buffering
- Frame rate calculation
- Cryptography examples
- Swing GUI demonstrations
- Threading examples
- Network programming

### Oracle Tools
- PL/SQL table operations
- Cursor loops and examples
- Database tuning queries
- Performance monitoring scripts

## 💻 Technical Stack

### Languages
- Java (AWT, Swing, 2D, Crypto, JDBC)
- C/C++ (ANSI, platform-specific)
- Perl (CGI, advanced features)
- Python
- SQL (PL/SQL, T-SQL)
- Shell scripts (bash, csh)

### Platforms
- Unix/Linux
- Windows (95, NT, 2000)
- DOS
- OS/2
- VMS
- Macintosh (Classic)

### Build Systems
- Make
- imake
- Platform-specific batch files

## 📖 Usage

### Viewing Examples
Navigate to the `organized_files/code_scripts_markup/` directory to browse source code examples by language and topic.

### Running Examples
- **Java:** Compile with `javac` and run with `java`
- **C/C++:** Compile with appropriate compiler (gcc, clang, MSVC)
- **Perl:** Run with `perl` interpreter
- **Python:** Run with `python` interpreter
- **Shell scripts:** Execute with appropriate shell (bash, csh)

### Documentation
Refer to README files in `organized_files/documents_text_help/` for specific book sections and examples.

## ⚠️ Notes

### Historical Context
This archive represents programming examples and documentation from the late 1990s to early 2000s. Some code may:
- Use deprecated APIs or practices
- Require older runtime environments
- Reference outdated technologies
- Need adaptation for modern systems

### Dependencies
The archive contains compiled binaries requiring appropriate runtimes:
- Java Runtime Environment for .class and .jar files
- C/C++ compilers for source code
- Perl interpreter for .pl files
- Python interpreter for .py files
- Oracle database for PL/SQL examples
- Platform-specific OS for executables

### File Organization
- Maintains original FTP directory structure via HTML index files
- Files are organized by type (binaries, source, docs, etc.)
- ZIP archives have been extracted for easier access
- Some content appears in multiple locations (cjkv vs ujip directories)

## 🤝 Contributing

This is a historical archive intended for educational purposes. If you find issues or have improvements:

1. Fork the repository
2. Create a branch for your changes
3. Make your improvements
4. Submit a pull request

## 📄 License

This archive contains materials from O'Reilly publications. The code examples and documentation are typically provided for educational purposes. Please refer to individual book licenses and O'Reilly's terms of use for specific usage rights.

## 🔗 Related Resources

- [O'Reilly Media](https://www.oreilly.com/)
- [Original FTP Source](ftp://ftp.st.ryukoku.ac.jp/pub/published/oreilly/)

## 📊 Statistics

- **Total Files:** 19,040
- **Languages Covered:** Java, C/C++, Perl, Python, JavaScript, SQL, Shell
- **Platforms:** Unix/Linux, Windows, DOS, OS/2, VMS, Mac
- **Books Represented:** 50+ O'Reilly titles

## 📝 Acknowledgments

This archive was scraped from the O'Reilly FTP mirror at Ryukoku University, Japan. The materials are from O'Reilly & Associates, Inc. and various authors who contributed to the O'Reilly book series.

---

**Last Updated:** June 2026  
**Archive Date:** Historical archive from late 1990s/early 2000s
