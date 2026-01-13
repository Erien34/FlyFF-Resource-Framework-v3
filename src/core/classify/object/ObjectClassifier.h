#pragma once

#include "data/object/ObjectCandidate.h"
#include "data/object/ObjectFacts.h"
#include "data/object/ObjectClassification.h"
#include "ObjectClassificationRules.h"

namespace core::classify::object
{

class ObjectClassifier
{
public:
    static data::object::ObjectClassification classify(
        const data::object::ObjectCandidate& candidate,
        const data::object::ObjectFacts& facts,
        const ObjectClassifierConfig& cfg);
};

}
