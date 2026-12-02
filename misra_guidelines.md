# Complete MISRA C:2012 / MISRA C:2023 Directives & Rules Reference

**Disclaimer:** The official MISRA C standard documents (MISRA C:2012, Amendments 1–4, and MISRA C:2023) are copyrighted intellectual property of The MISRA Consortium Limited. This reference provides a complete index of the **Directives** and **Rules** (covering C90, C99, C11, and C18) with concise technical summaries and enforcement categories for engineering reference and compliance checklists. For full rationales, exceptions, and formal definitions, consult the official MISRA C:2023 publication.

---

## Classification Key

* **Mandatory:** Must always be obeyed; deviations are not permitted.  
* **Required:** Must be obeyed unless supported by a formal, documented deviation.  
* **Advisory:** Recommendations to improve safety and clarity; deviations require formal justification but less rigorous sign-off.  
* **Directive (Dir):** Guidelines where compliance cannot be verified solely by inspecting source code (requires process, design, or toolchain documentation).  
* **Rule:** Guidelines whose compliance can be checked directly against the source code.

---

## Directives (Dir 1.1 – Dir 5.3)

| ID | Category | Summary |
| :---- | :---- | :---- |
| **Dir 1.1** | Required | Any implementation-defined behavior on which the output of the program depends shall be documented and understood. |
| **Dir 2.1** | Required | All source files shall compile without any compilation errors. |
| **Dir 3.1** | Required | All code shall be traceable to documented requirements. |
| **Dir 4.1** | Required | Run-time failures shall be minimized. |
| **Dir 4.2** | Advisory | All usage of assembly language should be documented. |
| **Dir 4.3** | Required | Assembly language shall be encapsulated and isolated. |
| **Dir 4.4** | Advisory | Sections of code should not be "commented out". |
| **Dir 4.5** | Advisory | Identifiers in the same name space with overlapping visibility should be typographically unambiguous. |
| **Dir 4.6** | Advisory | `typedef`s that indicate size and signedness should be used in place of the basic numerical types. |
| **Dir 4.7** | Required | If a function returns error information, then that error information shall be tested. |
| **Dir 4.8** | Advisory | If a pointer to a structure or union is never dereferenced within a translation unit, then the implementation of the object should be hidden (opaque pointers). |
| **Dir 4.9** | Advisory | A function should be used in preference to a function-like macro where they are interchangeable. |
| **Dir 4.10** | Required | Precautions shall be taken in order to prevent the contents of a header file being included more than once. |
| **Dir 4.11** | Required | The validity of values passed to library functions shall be checked. |
| **Dir 4.12** | Required | Dynamic memory allocation shall not be used. |
| **Dir 4.13** | Advisory | Functions which are designed to provide operations on a resource should be called in an appropriate sequence. |
| **Dir 4.14** | Required | The validity of values received from external sources shall be checked. |
| **Dir 4.15** | Required | Evaluation of floating-point expressions shall not lead to the undetected generation of infinities and NaNs. |
| **Dir 5.1** | Required | There shall be no data races between threads. |
| **Dir 5.2** | Required | There shall be no deadlocks between threads. |
| **Dir 5.3** | Required | There shall be no dynamic thread creation. |

---

## Section 1: A Standard C Environment

| Rule | Category | Summary |
| :---- | :---- | :---- |
| **Rule 1.1** | Required | The program shall contain no violations of the standard C syntax and constraints, and shall not exceed the implementation's translation limits. |
| **Rule 1.2** | Advisory | Language extensions should not be used. |
| **Rule 1.3** | Required | There shall be no occurrence of undefined or critical unspecified behavior. |
| **Rule 1.4** | Required | Emergent language features (such as C11/C18 features not yet explicitly vetted by older guidelines) shall not be used inappropriately. |
| **Rule 1.5** | Required | Obsolescent language features shall not be used. |

---

## Section 2: Unused Code

| Rule | Category | Summary |
| :---- | :---- | :---- |
| **Rule 2.1** | Required | A project shall not contain unreachable code. |
| **Rule 2.2** | Required | There shall be no dead code (operations that execute but whose results are never used). |
| **Rule 2.3** | Advisory | A project should not contain unused type declarations. |
| **Rule 2.4** | Advisory | A project should not contain unused tag declarations. |
| **Rule 2.5** | Advisory | A project should not contain unused macro declarations. |
| **Rule 2.6** | Advisory | A function should not contain unused label declarations. |
| **Rule 2.7** | Advisory | There should be no unused parameters in functions. |
| **Rule 2.8** | Advisory | A project should not contain unused object definitions. |

---

## Section 3: Comments

| Rule | Category | Summary |
| :---- | :---- | :---- |
| **Rule 3.1** | Required | The character sequences `/*` and `//` shall not be used within a comment. |
| **Rule 3.2** | Required | Line-splicing (`\`) shall not be used in `//` comments. |

---

## Section 4: Character Sets and Lexical Conventions

| Rule | Category | Summary |
| :---- | :---- | :---- |
| **Rule 4.1** | Required | Octal and hexadecimal escape sequences shall be terminated. |
| **Rule 4.2** | Advisory | Trigraphs should not be used. |

---

## Section 5: Identifiers

| Rule | Category | Summary |
| :---- | :---- | :---- |
| **Rule 5.1** | Required | External identifiers shall be distinct. |
| **Rule 5.2** | Required | Identifiers declared in the same scope and name space shall be distinct. |
| **Rule 5.3** | Required | An identifier declared in an inner scope shall not hide an identifier declared in an outer scope. |
| **Rule 5.4** | Required | Macro identifiers shall be distinct. |
| **Rule 5.5** | Required | All macro identifieers should start with m\_ |
| **Rule 5.6** | Required | A `typedef` name shall be a unique identifier. |
| **Rule 5.7** | Required | A tag name shall be a unique identifier. |
| **Rule 5.8** | Required | Identifiers that define objects or functions with external linkage shall be unique. |
| **Rule 5.9** | Advisory | Identifiers that define objects or functions with internal linkage should be unique. |

---

## Section 6: Types

| Rule | Category | Summary |
| :---- | :---- | :---- |
| **Rule 6.1** | Required | Bit-fields shall only be declared with an appropriate type (`unsigned int`, `signed int`, or `_Bool`). |
| **Rule 6.2** | Required | Single-bit named bit-fields shall not be of a signed type. |
| **Rule 6.3** | Required | A bit-field shall not be declared as a member of a union. |

---

## Section 7: Literals and Constants

| Rule | Category | Summary |
| :---- | :---- | :---- |
| **Rule 7.1** | Required | Octal constants shall not be used. |
| **Rule 7.2** | Required | A `u` or `U` suffix shall be applied to all integer constants that are represented in an unsigned type. |
| **Rule 7.3** | Required | The lowercase character `l` shall not be used in a literal suffix. |
| **Rule 7.4** | Required | A string literal shall not be assigned to an object unless the object's type is pointer to `const`\-qualified `char`. |
| **Rule 7.5** | Mandatory | The argument of an integer constant macro shall have an appropriate form. |
| **Rule 7.6** | Required | The small integer variants of the minimum-width integer constant macros shall not be used. |

---

## Section 8: Declarations and Definitions

| Rule | Category | Summary |
| :---- | :---- | :---- |
| **Rule 8.1** | Required | Types shall be explicitly specified (no implicit `int`). |
| **Rule 8.2** | Required | Function types shall be in prototype form with named parameters. |
| **Rule 8.3** | Required | All declarations of an object or function shall use the same names and type qualifiers. |
| **Rule 8.4** | Required | A compatible declaration shall be visible when an object or function with external linkage is defined. |
| **Rule 8.5** | Required | An external object or function shall be declared once in one and only one file. |
| **Rule 8.6** | Required | An identifier with external linkage shall have exactly one external definition. |
| **Rule 8.7** | Advisory | Functions and objects should not be defined with external linkage if they are referenced in only one translation unit. |
| **Rule 8.8** | Required | The `static` storage class specifier shall be used in all declarations of objects and functions that have internal linkage. |
| **Rule 8.9** | Advisory | An object should be defined at block scope if its identifier only appears in a single function. |
| **Rule 8.10** | Required | An `inline` function shall be declared with the `static` storage class. |
| **Rule 8.11** | Advisory | ~~When an array with external linkage is declared, its size should be explicitly specified.~~ |
| **Rule 8.12** | Required | Within an enumerator list, the value of an implicitly-specified enumeration constant shall be unique. |
| **Rule 8.13** | Advisory | A pointer should point to a `const`\-qualified type whenever possible. |
| **Rule 8.14** | Required | ~~The `restrict` type qualifier shall not be used.~~ |
| **Rule 8.15** | Required | All declarations of an object with an alignment specification shall specify the same alignment.    Whenever you use `_Alignas` (C) or `alignas` (C++) on multiple declarations of the same object, keep the alignment expression identical. |
| **Rule 8.16** | Advisory | The alignment specification of zero should not appear in an object declaration.  In C, an alignment specifier such as \_Alignas(0) has a special language rule: passing 0 is ignored and does not enforce an alignment requirement. However, coding standards and static analysis guidelines (such as MISRA C or CERT rules) often prohibit an alignment specification of 0 on object declarations because it adds visual noise, can confuse readers who expect a real alignment boundary, and may hide incomplete or broken alignment expressions (such as a macro that evaluates to 0).&nbsp; |
| **Rule 8.17** | Advisory | At most one explicit alignment specifier should appear in an object declaration. |

---

## Section 9: Initialization

| Rule | Category | Summary |
| :---- | :---- | :---- |
| **Rule 9.1** | Mandatory | The value of an object with automatic storage duration shall not be read before it has been set. |
| **Rule 9.2** | Required | The initializer for an aggregate or union shall be enclosed in braces. |
| **Rule 9.3** | Required | Arrays shall not be partially initialized. |
| **Rule 9.4** | Required | An element of an object shall not be initialized more than once. |
| **Rule 9.5** | Required | Where designated initializers are used to initialize an array object, the size of the array shall be specified explicitly. |
| **Rule 9.6** | Required | An initializer using chained designators shall not contain initializers without designators. |
| **Rule 9.7** | Mandatory | Atomic objects shall be appropriately initialized before being accessed. |

---

## Section 10: The Essential Type Model

| Rule | Category | Summary |
| :---- | :---- | :---- |
| **Rule 10.1** | Required | Operands shall not be of an inappropriate essential type. |
| **Rule 10.2** | Required | Expressions of essentially character type shall not be used inappropriately in addition and subtraction operations. |
| **Rule 10.3** | Required | The value of an expression shall not be assigned to an object with a narrower essential type or of a different essential type category. |
| **Rule 10.4** | Required | Both operands of an operator in which the usual arithmetic conversions are performed shall have the same essential type category. |
| **Rule 10.5** | Advisory | The value of an expression should not be cast to an inappropriate essential type. |
| **Rule 10.6** | Required | The value of a composite expression shall not be assigned to an object with wider essential type. |
| **Rule 10.7** | Required | If a composite expression is used as one operand of an operator in which the usual arithmetic conversions are performed, then the other operand shall not have wider essential type. |
| **Rule 10.8** | Required | The value of a composite expression shall not be cast to a different essential type category or a wider essential type. |

---

## Section 11: Pointer Type Conversions

| Rule | Category | Summary |
| :---- | :---- | :---- |
| **Rule 11.1** | Required | Conversions shall not be performed between a pointer to a function and any other type. |
| **Rule 11.2** | Required | Conversions shall not be performed between a pointer to an incomplete type and any other type. |
| **Rule 11.3** | Required | A cast shall not be performed between a pointer to object type and a pointer to a different object type. |
| **Rule 11.4** | Advisory | A conversion should not be performed between a pointer to object and an integer type. |
| **Rule 11.5** | Advisory | A conversion should not be performed from pointer to `void` into pointer to object. |
| **Rule 11.6** | Required | A cast shall not be performed between pointer to `void` and an arithmetic type. |
| **Rule 11.7** | Required | A cast shall not be performed between pointer to object and a non-integer arithmetic type. |
| **Rule 11.8** | Required | A cast shall not remove any `const` or `volatile` qualification from the type pointed to by a pointer. |
| \*\*Rule |  |  |

&nbsp;