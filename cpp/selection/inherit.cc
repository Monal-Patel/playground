#include <print.h>

enum visc_type
{
    visc_const,
    visc_suth
};

struct visc_law_t
{
    virtual double comp_visc(const double& T) const = 0;
};

struct const_visc_t : visc_law_t
{
    virtual double comp_visc(const double& T) const
    {
        print("const");
        return 0.09;
    };
};

struct suth_visc_t : visc_law_t
{
    virtual double comp_visc(const double& T) const
    {
        print("suth");
        return 6.0*T;
    };
};
struct param_t
{
    const visc_law_t& vtype;
};

struct prim_t
{
    double o = 9.0;
};

void compute_visc_terms(int i, int j, int k, const auto& prims, const param_t& params)
{
    const auto visc = params.vtype.comp_visc(1.0);
    print("i, j, k:", i, j, k);
}

visc_law_t* create_visc(const visc_type& vt)
{
    switch(vt)
    {
        case visc_const: return new const_visc_t();
        case visc_suth:  return new suth_visc_t();
    }
    return nullptr;
}

int main(int argc, char** arv)
{
    prim_t array;
    visc_law_t* vlaw = create_visc(visc_const);
    param_t params{*vlaw};
    compute_visc_terms(2, 6, 5, array, params);
    delete vlaw;
    return 0;
}