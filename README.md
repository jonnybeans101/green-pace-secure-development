# Green Pace | Secure Software Development

**Jonathan Perez**  
Computer Science — Southern New Hampshire University (SNHU)  
CS 405: Secure Coding | Academic portfolio

## Overview

This portfolio demonstrates my approach to secure software development through a security policy for the Green Pace case study, a technical presentation, hands-on C++ coding exercises, and a reflection on secure engineering practices. It brings together policy design, implementation-level security, risk assessment, and verification in a DevSecOps workflow.

## Major Projects

| Artifact | Description |
| --- | --- |
| [Project One — Security Policy](Secure-Development-Policy.docx) | Ten core security principles, C/C++ coding standards, risk assessment, encryption, authentication, authorization, accounting, and automated enforcement guidelines. |
| [Project Two — Security Policy Presentation](Security-Policy-and-Testing.pptx) | Explains defense in depth, a threat matrix, coding standards, risk prioritization, automated security checks, and five documented string-validation test cases. |
| [Presentation Narration Script](Security-Presentation-Transcript.docx) | Supporting slide-by-slide explanation of the security policy, testing, risks, and recommendations. |
| [Portfolio Journal Reflection](Secure-Development-Reflection.docx) | Reflects on secure coding standards, the cost and impact of mitigation, and zero-trust principles. |

## Coding Exercises

Each ZIP archive contains the saved coursework or supporting evidence. Individual C++ source files are also included for convenient review directly on GitHub.

| Topic | ZIP archive | Source sample |
| --- | --- | --- |
| Numeric overflow | [Download ZIP](coding-exercises/01-Numeric-Overflow.zip) | [C++](source/NumericOverflows.cpp) |
| Buffer overflow | [Download ZIP](coding-exercises/02-Buffer-Overflow.zip) | [C++](source/BufferOverflow.cpp) |
| SQL injection | [Download ZIP](coding-exercises/03-SQL-Injection.zip) | [C++ / SQLite](source/SQLInjection.cpp) |
| Exception handling | [Download ZIP](coding-exercises/04-Exception-Handling.zip) | [C++](source/Exceptions.cpp) |
| Unit testing | [Download ZIP](coding-exercises/05-Unit-Testing.zip) | [Google Test](source/Module4-UnitTests.cpp) |
| Encryption exercise | [Download ZIP](coding-exercises/06-Encryption.zip) | [C++](source/Encryption.cpp) |
| Static code analysis | [Download evidence ZIP](coding-exercises/07-Static-Code-Analysis.zip) | Cppcheck results and supporting documentation |
| Green Pace string validation | [Download ZIP](coding-exercises/08-Green-Pace-String-Validation-Tests.zip) | [Visual Studio unit tests](source/GreenPace_StringValidation_Tests.cpp) |

## Skills Demonstrated

- Secure C++ coding, input validation, bounds checking, and exception handling
- Vulnerability identification, risk assessment, and mitigation prioritization
- SQL injection prevention and safe database interaction
- Unit testing, boundary testing, and static code analysis
- Encryption concepts, access controls, auditing, and defense in depth
- DevSecOps integration and security policy documentation

## Technical Environment

The exercises use C++, with SQLite for the database exercise, Google Test and the Visual Studio Native Unit Test Framework for testing, and Cppcheck / Visual Studio tooling for static analysis evidence. Each exercise is independent; original course project settings and dependencies may be required to compile it. This portfolio is not a single deployable application.

The saved Project Two presentation documents five passing Visual Studio string-validation cases: ordinary input, the exact maximum length, input over the limit, very long input, and empty input under a length-only requirement.

## Reflection

Through CS 405, I learned that secure coding must be incorporated from the beginning of development. A consistent coding standard supports more reliable engineering, risk assessment helps prioritize limited resources, and zero trust reinforces verification and least privilege. I intend to apply these principles throughout future software projects, from design through testing and deployment.

## Academic Use

These are educational exercises and case-study materials, not production-ready security implementations. Some examples illustrate insecure practices intentionally; the XOR encryption exercise uses a demonstration key and is not suitable for protecting real data. The source samples and archives preserve the coursework as saved, rather than representing a newly tested or production-hardened release.
