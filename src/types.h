#ifndef BE_TYPES_H
#define BE_TYPES_H

#include <memory>
#include <vector>
#include <string>
#include <unordered_map>

#include <openssl/bn.h>
#include <openssl/ec.h>

namespace BE
{

class ECCContext;

/*==============================================================
    Smart Pointer
==============================================================*/

using BN_ptr =
    std::unique_ptr<BIGNUM, decltype(&BN_free)>;

using ECPoint_ptr =
    std::unique_ptr<EC_POINT, decltype(&EC_POINT_free)>;


using ECPoint_sptr = std::shared_ptr<EC_POINT>;

/*  Public-key directory entry  */
struct PublicKey
{
    uint32_t id = 0;
    std::string name;
    ECPoint_sptr pk;
};
using PublicKeyEntry = PublicKey;

/*  Public parameters  */
struct PublicParameters
{
    std::shared_ptr<ECCContext> ecc;
    ECPoint_ptr G{nullptr, EC_POINT_free};
    BN_ptr order{nullptr, BN_free};
    std::unordered_map<uint32_t, PublicKey> directory;
};

/*  User  */
struct User
{
    uint32_t id = 0;
    std::string name;
    BN_ptr sk{nullptr, BN_free};          // a_u
    ECPoint_ptr pk{nullptr, EC_POINT_free}; // g^{a_u}
};

/*  LSS matrix (entries owned by the matrix)  */
struct LSSMatrix
{
    std::vector<std::vector<BIGNUM*>> matrix;
    std::vector<std::string> rho;

    LSSMatrix() = default;
    LSSMatrix(const LSSMatrix&) = delete;
    LSSMatrix& operator=(const LSSMatrix&) = delete;
    ~LSSMatrix() { Clear(); }

    void Clear()
    {
        for(auto& row : matrix)
            for(auto* b : row)
                if(b) BN_free(b);
        matrix.clear();
        rho.clear();
    }
    size_t Rows() const { return matrix.size(); }
    size_t Cols() const { return matrix.empty() ? 0 : matrix[0].size(); }
};

/*  Header (ciphertext)  */
struct Header
{
    std::vector<ECPoint_ptr> C;   // C_i = PK_{rho(i)}^{lambda_i}
    LSSMatrix matrix;
    std::string policy;
    std::unordered_map<uint32_t, PublicKey> directory;

    void Clear()
    {
        C.clear();
        matrix.Clear();
        policy.clear();
        directory.clear();
    }
};

/*  Partial decryption  */
struct PartialKey
{
    uint32_t id = 0;
    ECPoint_ptr D{nullptr, EC_POINT_free};
};

/*  Session key  */
struct SessionKey
{
    ECPoint_ptr K{nullptr, EC_POINT_free};
};

}

#endif