## Meeting Notes – Sprint 1
**Date:** 24.10.2025 – 12:00-13:00

**Participants:**
- Aykhan Najafov
- Hassan Sayad
- Nurgül Gündüz
- Rafin Jahan
- Thanh Vo
- **TA:** Toikka Henrik

---

## 1. Summary of Works (Before Meeting)

| Member | Work Done |
| --- | --- |
| Hassan | Created initial GUI sketch inspired by LTSpice and made initial Project Plan based on the team’s needs. |
| Hassan | Attempted setting up ImGui + SFML + CMake, but static linking error persists. Used ChatGPT without success. |
| Vo Thanh | Experimented with MNA solver library integration & partially drafted Netlist parser. |
| Group | Drafted project plan (Word file), but not uploaded to repository yet. No UML class diagram or issue board. |

---

## 2. Challenges & Discussions

### GUI & CMake Setup Issues
- ImGui + SFML build gives static linking error.
- Team unsure about proper CMake setup & library integration.
- TA suggested pushing code to a branch so he can test/debug.

### Lack of Class Architecture
- No UML diagram or defined architecture yet.
- TA emphasized importance of deciding classes & responsibilities before coding.

### Understanding MNA & ODEint
- Difficulty understanding how to generate matrices for modified nodal analysis.
- Unsure how Boost ODEint integrates with circuit differential equations.
- TA pointed to resources and encouraged starting with a basic RLC circuit.

### GUI Implementation Concept Still Unclear
- How snapping, wires, nodes, and drag/drop logic will work is unclear.
- Team decided first goal is a blank ImGui/SFML canvas build.

### Sprint Delay
- Sprint 1 tasks must be completed by Sunday.
- Repository currently has no working code or documentation.

---

## 3. Agreed Action Points (Next Steps)

| Member            | Task |
|-------------------|------|
| **Aykhan Najafov** | Prepare Sprint 1 meeting summary and report. |
| **Hassan Sayad**  | Push ImGui + SFML current attempt to new Git branch for TA review. |
| **Vo Thanh**      | Draft initial UML class diagram & share by end of week + initial backend DC implementations. |
| **All members** | Finalize and upload project plan into `plan/` folder in repository. |
| **All Members**   | Explore ImGui + SFML basics individually (at least build a blank canvas). |
| **All Members**   | Study simple RLC example with modified nodal analysis. |
| **After GUI Build** | Create GitLab Issue Board (New/Open/Save/Help, toolbar, canvas setup, etc.). |
---

## 4. Project Status (After meeting)
- Project plan near finalization.
- Have not uploaded libraries into repository yet.
- CMake + GUI framework not building successfully yet.
- Close to no class templates or code committed.
- Sprint 1 is behind but expected progress by Sunday.
- TA approved starting simple (DC RLC simulation first).

## 5. TO-DOs summary
- Create a UML class diagram before dividing them among
members. (important and urgent)
- Understand Modified Nodal Analysis for circuit simulation.
- Resolve ImGui and SFML build issues. Everyone should look
into these libraries
- Make final changes to the Project Plan (till Sunday)
- Divide work among members based on their preference and
expertise.

**Next TA&group meeting:** 31.10.2025 - 12:00 (Sprint 2 review).

## Meeting Notes - Sprint 2

**Date:** 31.10.2025 – 12:00–12:45  
**Participants:**
- Hassan Sayad  
- Nurgül Gündüz  
- Rafin Jahan  
- Thanh Vo  
**TA:** Toikka Henrik  

---

## 1. Summary of Works (Before Meeting)

| Member | Work Done |
|---------|------------|
| **Aykhan Najafov** | Reviewed GUI class responsibilities, and updated Sprint 1 report. |
| **Hassan Sayad** | Continued GUI implementation; worked on canvas, component placement, and explored grid snapping methods. |
| **Nurgül Gündüz** | Worked on GUI components assigned from the UML diagram (component rendering). |
| **Rafin Jahan** | Focused on backend – further developed MNA solver and tested simple RLC circuit simulation. |
| **Thanh Vo** | Continued work on netlist parser and class integration with the backend solver. |
| **Group** | Discussed integration plan between GUI and backend modules; reviewed division of GUI classes from previous sprint. |

---

## 2. Challenges & Discussions

### Wiring System Design
- Main topic of the meeting was how to handle **connections (wires) between components** in the schematic editor.  
- Several approaches were discussed, such as:  
  - Node-based connection representation  
  - Manual linking via wire objects  
  - Auto-snapping between nearby pins  
- Team agreed to **experiment with multiple methods** and compare usability before finalizing.

### GUI Grid Implementation
- Need for a **snap-to-grid system** to align components and wires accurately.  
- Grid design should be flexible and visually subtle to maintain a clean canvas.

### Project Timeline & Integration
- TA asked whether the project could be completed on time.  
- Team confirmed the timeline is **realistic**, provided that wiring logic and GUI–backend integration are completed soon.  
- Agreed to start integration tests immediately after the wiring prototype is working properly.

---

## 3. Agreed Action Points (Next Steps)

| Member | Task |
|---------|------|
| **Hassan Sayad** | Implement Main SFML application class which is connected to Circuit Controller and Schematic Editor |
| **Nurgül Gündüz** | Implement Schematic Editor class |
| **Rafin Jahan** | Implement Main SFML application class which is connected to Circuit Controller and Schematic Editor |
| **Thanh Vo** | Work on the AC Analysis and the Toolbar in frontend. |
| **Aykhan Najafov** | Work on Schematic Editor. Sprint 2 summary. |

---

## 4. Project Status (After Meeting)

- GUI framework successfully builds; base canvas functional.  
- Component rendering progressing well.  
- Wiring design under development – prototype planned before next sprint.  
- Backend solver (MNA) can simulate simple DC circuits.  
- Integration phase expected to begin after wiring prototype is stable.  

---

## 5. TO-DOs Summary

- Finalize **wiring implementation approach** before next sprint.  
- Implement **grid snapping system** in GUI. 
- Begin **initial GUI–backend integration tests** once wiring prototype is ready.  

---

**Next TA & Group Meeting:** 07.11.2025 – 12:00 (Sprint 3 Planning)
