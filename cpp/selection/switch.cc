#include <print.h>

enum visc_type
{
    visc_const,
    visc_suth
};

struct param_t
{
    visc_type vtype;
    double const_visc(const double& T) const
    {
        print("const");
        return 0.09;
    }
    double suth_visc(const double& T) const
    {
        print("suth");
        return 6.0*T;
    }
    double comp_visc(const double& T) const
    {
        switch(vtype)
        {
            case visc_const: return const_visc(T);
            case visc_suth:  return suth_visc (T);
        }
        return 1.0;
    }
};

struct prim_t
{
    double o = 9.0;
};

void compute_visc_terms(int i, int j, int k, const auto& prims, const param_t& params)
{
    const auto visc = params.comp_visc(1.0);
    print("i, j, k:", i, j, k);
}

int main(int argc, char** arv)
{
    prim_t array;
    param_t params{visc_suth};
    compute_visc_terms(2, 6, 5, array, params);
    return 0;
}