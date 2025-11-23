# Wire Node Number Transfer Flow

## Overview

When a wire is completed (ESC pressed), the node number is transferred based on where the wire ends. There are two main scenarios:

---

## Scenario 1: Wire Connects Two Components (Both Ends on Components)

**Location:** `App.cpp`, lines 1655-1705

### Flow:

1. **User draws wire from Component A to Component B and presses ESC**

   - `currentWire.startComponentIndex` = A's index
   - `currentWire.endComponentIndex` = B's index
   - `currentWire.carriedNodeNumber` = node from A's starting position

2. **Create Node Connection** (line 1658)

   ```cpp
   createNodeConnection(
       currentWire.startComponentIndex, currentWire.startNodeIndex,
       currentWire.endComponentIndex, currentWire.endNodeIndex);
   ```

   - This merges the node networks of both components
   - Both components now share the SAME node number

3. **Get Merged Node Number** (lines 1663-1665)

   ```cpp
   int mergedNodeNumber = getNodeNumber(
       currentWire.startComponentIndex, currentWire.startNodeIndex);
   if (mergedNodeNumber != -1 &&
       mergedNodeNumber != currentWire.carriedNodeNumber) {
   ```

   - Retrieves the NEW merged node number
   - If different from wire's original node, updates it

4. **Update Wire's Node Number** (line 1671)

   ```cpp
   visualWires.back().carriedNodeNumber = mergedNodeNumber;
   ```

   - Wire now carries the merged node number

5. **Store Merged Node at ALL Wire Points** (lines 1680-1686)

   ```cpp
   auto& savedWire = visualWires.back();
   for (const ImVec2& pt : savedWire.points) {
       auto key = positionToKey(pt);
       // Remove old entry
       if (positionToWireCarryNodeNumber.find(key) != ...) {
           positionToWireCarryNodeNumber.erase(key);
       }
       // Store merged node at every point on the wire
       storeWireCarryNodeAtPosition(mergedNodeNumber, pt);
   }
   ```

   - **IMPORTANT:** The entire wire (start, middle, every point, end) gets the SAME merged node number
   - This allows new wires drawn from ANY point on the wire to inherit the correct node

6. **Sync Components and Rebuild** (lines 1700-1705)
   ```cpp
   syncComponentNodesFromWireCarry();
   updateCircuitComponentNodes();
   ensureWireConsistency();
   ```
   - Update all component node numbers based on wire positions
   - Rebuild the circuit
   - Verify wire consistency

---

## Scenario 2: Wire Connects Component to Existing Wire

**Location:** `App.cpp`, lines 1705-1730

### Flow:

1. **Wire Ends on Existing Wire** (line 1711)

   ```cpp
   int existingWireIndex = findWireAtPoint(wireEndPoint, 15.0f);
   ```

   - Search for an existing wire within 15 pixels of the new wire's endpoint

2. **Get Existing Wire's Node Number** (lines 1713-1714)

   ```cpp
   int existingWireNodeNumber = getWireNodeNumber(existingWireIndex);
   ```

   - Retrieve the node number that the existing wire is carrying

3. **Connect Component to Wire's Node** (lines 1717-1721)

   ```cpp
   connectComponentToWireNode(currentWire.startComponentIndex,
                              currentWire.startNodeIndex,
                              existingWireNodeNumber);
   ```

   - Connects the component to the SAME node as the existing wire
   - Component now has the same node number as the existing wire

4. **Clear and Update** (lines 1723-1726)
   ```cpp
   clearComponentWireCarryNodes(currentWire.startComponentIndex);
   updateAllComponentNodeValues();
   updateCircuitComponentNodes();
   ```
   - Remove stale wire-carry data from the component
   - Rebuild and update the circuit

---

## Key Transfer Mechanisms

### When Node is Transferred TO Component:

- **Location:** `createNodeConnection()` function
- **How:** Component nodes are updated to match the merged node number
- **Result:** Component's `nodeA` or `nodeB` = merged node number

### When Node is Transferred TO Wire:

- **Location:** Lines 1671 and 1686
- **How:** Wire's `carriedNodeNumber` is updated, then stored at EVERY point on the wire
- **Result:** Every point on the wire stores the same node number in `positionToWireCarryNodeNumber`

### When New Wire Inherits From Existing Wire:

- **Location:** `getNodeNumberAtPosition()` function (checks wire points)
- **How:** When user starts drawing new wire, it calls `getNodeNumberAtPosition()` which checks all wire points
- **Result:** New wire gets `carriedNodeNumber` from the point it started on

---

## Important Constants

- **SNAP_DISTANCE:** 15-20 pixels - tolerance for snapping wires to components/wires
- **Wire consistency:** Every point on a wire MUST carry the same node number
- **Node inheritance:** New wires check wire positions FIRST before component nodes

---

## Summary of Node Transfer Path

```
Wire Start at Component A
    ↓
Wire drawn (carries A's node)
    ↓
Wire End at Component B
    ↓
createNodeConnection() merges A and B nodes
    ↓
Get merged node number
    ↓
Update wire.carriedNodeNumber = merged node
    ↓
Store merged node at EVERY point on wire in positionToWireCarryNodeNumber
    ↓
New wire can now inherit from ANY point on this wire
```
