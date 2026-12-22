float winterElapsed(){return spare0.w>0?spare0.w-1.:time;}
float christmasDaylight() {
 float localHour=spare0.y;
 if(localHour>=0.)return smoothstep(7.,9.,localHour)*(1.-smoothstep(15.,17.,localHour));

 // Ease from night to day, then mirror the transition back to night.
 const float legSeconds=15.*60.;
 float phase=fmod(winterElapsed(),2.*legSeconds);
 return smoothstep(0.,legSeconds,min(phase,2.*legSeconds-phase));
}
