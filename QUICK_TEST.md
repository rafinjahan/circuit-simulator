# Quick Manual Test Checklist

## Pre-Test

- [x] Code compiles without errors
- [x] Simulator starts successfully
- [x] All component images load
- [x] GUI framework initializes

## Quick Test Sequence (5 minutes)

### Test 1: Basic Movement (1 min)

- [ ] Create 1 resistor
- [ ] Move it around canvas
- [ ] Check that node numbers stay same (e.g., 3,4)
- [ ] Expected: Node numbers [3,4] stay constant

### Test 2: Wire Connection (1 min)

- [ ] Create 2 resistors R1, R2
- [ ] Draw wire from R1 B to R2 A
- [ ] Press ESC to complete
- [ ] Check console for merge message: "Merged node networks..."
- [ ] Expected: Nodes properly merge, no errors

### Test 3: Component Movement with Wire (1 min)

- [ ] Keep circuit from Test 2
- [ ] Move R2 along wire
- [ ] Check if R2's node A matches wire's node
- [ ] Move R2 away from wire
- [ ] Expected: Node updates when snapping to wire, reverts when moving away

### Test 4: Component Deletion (1 min)

- [ ] Keep circuit from Test 2
- [ ] Delete R2
- [ ] Check that R1 node numbers unchanged
- [ ] Expected: R1 still has original merged nodes, no change

### Test 5: Complete Circuit Movement (1 min)

- [ ] Create simple circuit: V1 → R1 → R2
- [ ] Select all items (Ctrl+A)
- [ ] Drag entire circuit
- [ ] Release
- [ ] Check: all items moved, node numbers unchanged
- [ ] Expected: Only positions changed, topology preserved

## Success Criteria

✅ **Movement Test**: Node numbers stay constant
✅ **Wire Connection**: Nodes merge with no conflicts
✅ **Snapping**: Components adopt wire nodes when close
✅ **Deletion**: Other components unaffected
✅ **Circuit Movement**: All items move together, topology intact
✅ **No Crashes**: Simulator remains stable
✅ **Console Output**: Shows expected sync/merge messages

## Failure Indicators

❌ Component node numbers change unexpectedly
❌ Wire connections don't merge properly
❌ Deleted components affect others' nodes
❌ Movements cause node number changes
❌ Simulator crashes
❌ No console output for operations

## If Test Fails

1. Check console output for error messages
2. Look for "Sync:" messages - should appear only after movement
3. Verify "Clearing wire-carry" messages after connections
4. Check "Merged node networks" messages for connections
5. Report any unexpected node number changes

## Additional Detailed Tests (Optional)

### Advanced Test 1: Multiple Wires

- Create 3 resistors in triangle
- Connect all three with wires
- Verify all connections merge properly

### Advanced Test 2: Rapid Movement

- Create circuit
- Rapidly drag component across multiple wires
- Verify stable behavior

### Advanced Test 3: Large Circuit

- Create 10+ components
- Connect them in complex pattern
- Move and delete various items
- Verify no performance issues

## Documentation Files Created

Created for reference:

- `TEST_PLAN.md` - Detailed test scenarios
- `FIX_SUMMARY.md` - What was fixed and why
- `CODE_REFERENCE.md` - Key code sections explained
