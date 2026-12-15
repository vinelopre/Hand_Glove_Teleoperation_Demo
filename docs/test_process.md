# Component test process

I set up a standard process for the electronics work in June 2024 so that every component was tested the same way before it went into the system. It had two parts: a pre-test checklist, and a component test report template.

## Pre-test checklist

**Visual inspection**
- [ ] Check for any visible damage to the component.
- [ ] Verify that all labels and markings are legible.
- [ ] Ensure that the leads and terminals are clean and intact.

**Documentation**
- [ ] Ensure that the component datasheet is available.
- [ ] Review the test plan and procedures.
- [ ] Confirm that all necessary documentation is complete.

**Test equipment**
- [ ] Verify that all required test equipment is available (multimeter, oscilloscope, power supply, etc.).
- [ ] Ensure that all test equipment is calibrated and within its calibration period.
- [ ] Check that all equipment is powered on and working correctly.

**Environmental conditions**
- [ ] Record the current environmental conditions (temperature, humidity, etc.).
- [ ] Ensure that the testing environment meets the requirements for the test.
- [ ] Ensure that the testing environment is not cluttered.

**Test setup**
- [ ] Confirm that the test setup matches the test plan.
- [ ] Verify that the component is correctly mounted and connected.
- [ ] Ensure that all connections are secure, with no loose wires.
- [ ] Check that all test probes and leads are properly connected.

**Safety**
- [ ] Confirm that all safety protocols are in place.
- [ ] Ensure that everyone involved in the test knows the safety procedures.
- [ ] Verify that emergency shut-off mechanisms are accessible.

**Power supply**
- [ ] Verify that the power supply settings match the component's requirements.
- [ ] Ensure that the power supply is properly connected to the component.
- [ ] Check for any signs of short circuits or incorrect connections.

**Initial readings**
- [ ] Take and record initial readings of key parameters (voltage, current, resistance).
- [ ] Compare them with expected values to confirm the component starts from a known baseline.

**Communication**
- [ ] Tell the relevant team members that the pre-test setup is complete.
- [ ] Confirm that communication channels are open for any issues during the test.

**Final review**
- [ ] Review the setup with another team member if possible.
- [ ] Confirm that every checklist item has been completed and signed off.

## Component test report template

Each test was written up with the same structure:

1. **Header:** test name, mentor, collaborators, components (supplier, manufacturer, part number), personnel
2. **Abstract:** the feature or principle under test, and the objective
3. **Introduction:** component details, background, objective
4. **Methodology:** visual inspection, environmental conditions, optional image
5. **Test procedure:** equipment, configuration, step-by-step testing, hypothesis
6. **Results:** observations
7. **Analysis:** performance evaluation, comparison with the hypothesis
8. **Conclusion:** summary, effectiveness, recommendations
9. **Sign-off:** tester name, signature, date

The on-hardware unit tests in `test/` are the firmware side of the same process.
