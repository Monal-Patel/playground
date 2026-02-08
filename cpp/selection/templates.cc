#include <print.h>

// #include <concepts>
// template <typename T> concept c_vlaw = requires(const T& example, const double& temperature)
// {
//     { example.comp_visc(temperature) } -> std::floating_point;
// };


struct const_visc_t
{
    double comp_visc(const double& T) const
    {
        print("const");
        return 0.09;
    };
};

struct bad_visc_t
{
    int comp_visc(const double& T) const
    {
        print("bad");
        return 100;
    };
};

struct suth_visc_t
{
    double comp_visc(const double& T) const
    {
        print("suth");
        return 6.0*T;
    };
};


template <typename vlaw_t>
struct param_t
{
    const vlaw_t& vtype;
};

struct prim_t
{
    double o = 9.0;
};

void compute_visc_terms(int i, int j, int k, const auto& prims, const auto& params)
{
    const auto visc = params.vtype.comp_visc(1.0);
    print("i, j, k:", i, j, k);
}

enum enum_visc_type
{
    e_const,
    e_bad,
    e_suth
};

constexpr static enum_visc_type e_vtype = e_const;

auto get_visc()
{
    if constexpr (e_vtype == e_const) return const_visc_t();
    else if constexpr (e_vtype == e_bad) return bad_visc_t();
    else return suth_visc_t();
}

int main(int argc, char** arv)
{
    prim_t array;
    auto vlaw = get_visc();
    param_t params{vlaw};
    compute_visc_terms(2, 6, 5, array, params);
    
    return 0;
}