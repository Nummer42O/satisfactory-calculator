#include "resource.hpp"

#include <iostream>


int main()
{
  Resource \
    bwd("Ballistic Warp Drive", 0.2),
    aies("AI Expansion Server", 0.256),
    bs("Biochemical Sculptor", 1),
    np("Nuclear Pasta", 1);

  Resource \
    tpr("Thermal Propulsion Rocket"),
    sc("Singularity Cell"),
    so("Superposition Oscilator"),
    dmc("Dark Matter Crystal");
  1 * bwd = 1 * tpr + 5 * sc + 2 * so + 40 * dmc;

  Resource \
    me("Modular Engine"),
    tm("Turbo Motor"),
    cs("Cooling System"),
    fmf("Fused Modular Frame");
  1 * tpr = 2.5 * me + 1 * tm + 3 * cs + 1 * fmf;

  Resource \
    motor("Motor"),
    rubber("Rubber"),
    sp("Smart Plating");
  1 * me = 2 * motor + 15 * rubber + 2 * sp;

  Resource \
    rotor("Rotor"),
    stator("Stator"),
    ecr("electromagnetic Control Rod"),
    co("Crystal Oscilator");
  5 * motor = 10 * rotor + 10 * stator;
  // 7.5 * motor = 3.75 * ecr + 7.5 * rotor;
  // 7.5 * motor = 3.75 * rotor + 3.75 * stator + 1.35 * co;

  Resource \
    ir("Iron Rod"),
    screws("Screws"),
    copperSheet("Copper Sheet"),
    steelPipe("Steel Pipe"),
    wire("Wire");
  4 * rotor = 20 * ir + 100 * screws;
  // 11.25 * rotor = 22.5 * copperSheet + 195 * screws;
  // 5 * rotor = 10 * steelPipe + 30 * wire;

  Resource \
    ii("Iron Ingot"),
    ai("Aluminum Ingot"),
    si("Steel Ingot");
  15 * ir = 15 * ii;
  // 52.5 * ir = 7.5 * ai;
  // 48 * ir = 12 * si;

  Resource \
    io("Iron Ore"),
    limestone("Limestone"),
    copperOre("Copper Ore"),
    sa("Sulfuric Acid"),
    water("Water");
  30 * ii = 30 * io;
  // 50 * ii = 25 * io + 40 * limestone;
  // 75 * ii = 40 * io + 10 * copperOre;
  // 100 * ii = 50 * io + 10 * sa;
  // 65 * ii = 35 * io + 20 * water;

  Resource \
    steelBeam("Steel Beam");
  40 * screws = 10 * ir;
  // 50 * screws = 13.5 * ii;
  // 260 * screws = 5 * steelBeam;

  5 * stator = 

  auto calculator = Calculator::get();
  calculator->calculate();
}