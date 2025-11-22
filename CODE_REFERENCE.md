# Key Code Sections - Component Node Synchronization

## 1. Helper Function: Find Wire-Carry Node Nearby

```cpp
int findWireCarryNodeNearby(ImVec2 position, float SNAP_DISTANCE = 20.0f) {
  auto key = positionToKey(position);
  auto it = positionToWireCarryNodeNumber.find(key);
  if (it != positionToWireCarryNodeNumber.end()) return it->second;

  // Nearby search within SNAP_DISTANCE
  for (const auto& entry : positionToWireCarryNodeNumber) {
    ImVec2 entryPos = ImVec2((float)entry.first.first, (float)entry.first.second);
    float dist = sqrt((entryPos.x - position.x)^2 + (entryPos.y - position.y)^2);
    if (dist <= SNAP_DISTANCE) {
      return entry.second;  // Found wire node near this position
    }
  }
  return -1;  // No wire node nearby
}
```

**Purpose:** Searches for wire-carried nodes at or near a given position
**Parameters:**

- `position`: Component's node position
- `SNAP_DISTANCE`: 20 pixels (how close component must be to wire to snap)

---

## 2. Helper Function: Sync Component Nodes from Wire-Carry

```cpp
void syncComponentNodesFromWireCarry() {
  for (int i = 0; i < (int)visualComponents.size(); ++i) {
    VisualComponent& comp = visualComponents[i];
    auto [nodeAPos, nodeBPos] = getComponentNodePositions(comp);

    // Check if nodeA position matches any wire-carry node
    int wireNodeA = findWireCarryNodeNearby(nodeAPos);
    if (wireNodeA != -1 && wireNodeA != comp.nodeA) {
      printf("Sync: Component %s nodeA -> wire node %d (was %d)\n",
             comp.name.c_str(), wireNodeA, comp.nodeA);
      comp.nodeA = wireNodeA;
      componentNodeToNumber[{i, 0}] = wireNodeA;
      storeNodeAtPosition(wireNodeA, nodeAPos);
    }

    // Check if nodeB position matches any wire-carry node
    int wireNodeB = findWireCarryNodeNearby(nodeBPos);
    if (wireNodeB != -1 && wireNodeB != comp.nodeB) {
      printf("Sync: Component %s nodeB -> wire node %d (was %d)\n",
             comp.name.c_str(), wireNodeB, comp.nodeB);
      comp.nodeB = wireNodeB;
      componentNodeToNumber[{i, 1}] = wireNodeB;
      storeNodeAtPosition(wireNodeB, nodeBPos);
    }
  }
}
```

**Purpose:** Updates all component node numbers based on current wire-carry positions
**Logic:**

1. For each component
2. Get its current node positions
3. Check if any wire-carry nodes are nearby
4. If found and different from current: adopt the wire's node number
5. Update all related maps

---

## 3. Helper Function: Clear Component Wire-Carry Nodes

```cpp
void clearComponentWireCarryNodes(int componentIndex) {
  if (componentIndex < 0 || componentIndex >= visualComponents.size()) return;

  VisualComponent& comp = visualComponents[componentIndex];
  auto [nodeAPos, nodeBPos] = getComponentNodePositions(comp);

  // Clear nodeA position
  auto nodeAPosKey = positionToKey(nodeAPos);
  if (positionToWireCarryNodeNumber.find(nodeAPosKey) !=
      positionToWireCarryNodeNumber.end()) {
    positionToWireCarryNodeNumber.erase(nodeAPosKey);
    printf("Clearing wire-carry node at component %s nodeA\n",
           comp.name.c_str());
  }

  // Clear nodeB position
  auto nodeBPosKey = positionToKey(nodeBPos);
  if (positionToWireCarryNodeNumber.find(nodeBPosKey) !=
      positionToWireCarryNodeNumber.end()) {
    positionToWireCarryNodeNumber.erase(nodeBPosKey);
    printf("Clearing wire-carry node at component %s nodeB\n",
           comp.name.c_str());
  }
}
```

**Purpose:** Removes stale wire-carry entries at a component's positions
**Why Needed:** After a wire connects to a component, old wire-carry data must be cleaned to prevent sync from reverting the connection

---

## 4. Movement Handler (After Mouse Release)

```cpp
if (ImGui::IsMouseReleased(ImGuiMouseButton_Left)) {
  if (isDraggingComponent) {
    // Step 1: Update component positions
    for (int compIndex : selectedComponents) {
      if (compIndex >= 0 && compIndex < visualComponents.size()) {
        VisualComponent& comp = visualComponents[compIndex];
        auto [nodeAPos, nodeBPos] = getComponentNodePositions(comp);

        storeNodeAtPosition(comp.nodeA, nodeAPos);
        storeNodeAtPosition(comp.nodeB, nodeBPos);
        printf("Updated component %s positions after movement\n", comp.name.c_str());
      }
    }

    // Step 2: Update wire positions FIRST
    for (int wireIndex : selectedWires) {
      if (wireIndex >= 0 && wireIndex < visualWires.size()) {
        VisualWire& wire = visualWires[wireIndex];
        if (!wire.points.empty() && wire.carriedNodeNumber >= 0) {
          ImVec2 wireStartPos = wire.points[0];
          storeWireCarryNodeAtPosition(wire.carriedNodeNumber, wireStartPos);
        }
        // ... also update end position
      }
    }

    // Step 3: Sync components based on NEW wire positions
    syncComponentNodesFromWireCarry();
    updateCircuitComponentNodes();
  }
  isDraggingComponent = false;
}
```

**Key Points:**

- Wires update positions BEFORE sync runs
- This ensures sync finds current wire positions, not old ones
- Components adopt wire nodes only if positioned on them

---

## 5. Wire Connection Cleanup (After Merge)

```cpp
// After creating node connection and updating wire's carried node
if (mergedNodeNumber != -1 && mergedNodeNumber != currentWire.carriedNodeNumber) {
  // Update wire's carried node with merged number
  visualWires.back().carriedNodeNumber = mergedNodeNumber;

  // Update wire positions with new merged node
  storeWireCarryNodeAtPosition(mergedNodeNumber, wireStartPoint);
  storeWireCarryNodeAtPosition(mergedNodeNumber, wireEndPoint);

  // Clear old wire-carry nodes from components
  clearComponentWireCarryNodes(currentWire.startComponentIndex);
  clearComponentWireCarryNodes(currentWire.endComponentIndex);

  // Now sync other components
  syncComponentNodesFromWireCarry();
  updateCircuitComponentNodes();
}
```

**Why This Order:**

1. Merge creates new node number
2. Wire is updated with merged node
3. Old wire-carry entries cleaned (prevents revert)
4. Sync finds new wire-carry positions
5. Other components updated as needed

---

## 6. Deletion Handler (Does NOT Sync)

```cpp
void deleteSelectedItems() {
  // ... delete wires and their wire-carry positions ...

  // ... delete components and their position mappings ...

  // Clean up orphaned sprites
  cleanupOrphanedSprites();

  // Rebuild circuit WITHOUT syncing
  updateAllComponentNodeValues();
  updateCircuitComponentNodes();  // <-- NO sync call here!

  // Clear selections
  clearAllSelections();
}
```

**Important:** No `syncComponentNodesFromWireCarry()` call!

- Prevents other components from changing node numbers
- Deletion only affects deleted items

---

## Data Structures Used

```cpp
// Maps position to wire-carried node number
// Key: (x, y) position rounded to grid
// Value: node number being carried by wire at that position
std::map<std::pair<int, int>, int> positionToWireCarryNodeNumber;

// Maps component and node index to node number
// Key: {componentIndex, nodeIndex} where nodeIndex is 0 (A) or 1 (B)
// Value: node number assigned to that component node
std::map<std::pair<int, int>, int> componentNodeToNumber;

// Maps position to node number (component positions)
// Similar to above but for tracking component positions
std::map<std::pair<int, int>, int> positionToNodeNumber;

// Wire-carried node number for each visual wire
struct VisualWire {
  int carriedNodeNumber;  // Node number this wire carries
  std::vector<ImVec2> points;  // Wire path points
  int startComponentIndex, endComponentIndex;  // Connected components
  // ... more fields ...
};

// Selected items for movement
std::vector<int> selectedComponents;
std::vector<int> selectedWires;
bool isDraggingComponent;  // True during drag, false at release
```

---

## Summary of Workflow

```
User Action → System Response

MOVEMENT:
  Drag components/wires → isDraggingComponent = true
  Release mouse → isDraggingComponent = false
    → Update positions
    → Update wire positions
    → Sync components to wire positions
    → Update circuit

WIRE CONNECTION:
  Complete wire (ESC/mode exit) → createNodeConnection()
    → Merge node networks
    → Update wire's carried node
    → Clear stale wire-carry data
    → Sync other components
    → Update circuit

DELETION:
  Press Delete → deleteSelectedItems()
    → Remove items
    → Clean position maps
    → Update circuit (NO SYNC)
    → Clear selection
```
