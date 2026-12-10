# Green Pace | Secure Software Development

**Author:** Jonathan Perez  
**Context:** CS 405, Southern New Hampshire University — October 2026

## Overview

An academic security engineering case study for a fictional organization, Green Pace. The project proposes a secure C/C++ development policy, risk-based remediation priorities, and a DevSecOps verification strategy.

## Project deliverables

| Artifact | Description |
| --- | --- |
| [Secure Development Policy](Secure-Development-Policy.docx) | Ten secure coding standards with compliant and noncompliant examples, risk assessment, automation recommendations, encryption and access-control policies. |
| [Security Policy and Testing](Security-Policy-and-Testing.pptx) | Presentation covering defense in depth, risk prioritization, unit testing and proposed security gates. |
| [Presentation Transcript](Security-Presentation-Transcript.docx) | Narration explaining the policy, test cases and recommendations. |
| [Development Reflection](Secure-Development-Reflection.docx) | Lessons on secure coding, risk-based mitigation and zero trust. |

## Technical skills demonstrated

- Secure C/C++ coding: input validation, string bounds, integer conversions, memory lifetime and parameterized SQL.
- Security architecture: defense in depth, least privilege, authentication, authorization, accounting and encryption.
- Security assurance: boundary testing, static analysis and proposed CI/CD security controls.
- Risk assessment and technical communication.

## Testing evidence

The presentation reports five passing Visual Studio native unit tests for a seven-character name-length policy: short valid input, exact maximum length, eight-character rejection, oversized input rejection and empty input acceptance under the length-only rule.

The original test source and executable are not included in this repository. These are documented historical results, not independently reproduced results. Static analysis tools and pipeline controls are proposed, not represented as deployed infrastructure.

## Reference frameworks

- [SEI CERT C++ Coding Standard](https://wiki.sei.cmu.edu/confluence/display/cplusplus)
- [NIST Secure Software Development Framework (SP 800-218)](https://doi.org/10.6028/NIST.SP.800-218)
- [OWASP Application Security Verification Standard](https://owasp.org/www-project-application-security-verification-standard/)

## Scope

Academic portfolio documentation, not a production security audit or a deployable application. Illustrative noncompliant examples are included for defensive education. Third-party materials remain subject to their respective rights.
