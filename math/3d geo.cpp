struct vec{
    ld x,y,z;
};

vec operator+(vec a,vec b){ return {a.x+b.x,a.y+b.y,a.z+b.z}; }
vec operator-(vec a,vec b){ return {a.x-b.x,a.y-b.y,a.z-b.z}; }
vec operator/(vec a,ld d){ return {a.x/d,a.y/d,a.z/d}; }
ld dot(vec a,vec b){ return a.x*b.x + a.y*b.y + a.z*b.z; }
ld norm(vec a){ return sqrt(dot(a,a)); }
