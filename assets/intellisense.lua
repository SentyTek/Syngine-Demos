--[[
    This file contains the Lua API exposed by Syngine for editor intellisense.
    It is intended for Lua language servers and should not be loaded by the engine.

    Recommended extension:
    https://marketplace.visualstudio.com/items?itemName=sumneko.lua

    Updated for version v0.0.1 (One Year Anniversary Edition) on 2026-04-14 by Senty.
]]

---@meta

---@alias SyngineComponentType
---| 'Transform'
---| 'TransformComponent'
---| 'Mesh'
---| 'MeshComponent'
---| 'Rigidbody'
---| 'RigidbodyComponent'
---| 'Billboard'
---| 'BillboardComponent'
---| 'Zone'
---| 'ZoneComponent'

---@alias SyngineRigidbodyShape
---| 'sphere'
---| 'box'
---| 'capsule'
---| 'capsule_tapered'
---| 'cylinder'
---| 'cylinder_tapered'
---| 'cone'
---| 'convex_hull'
---| 'plane'
---| 'mesh'
---| 'compound'

---@alias SyngineForceMode
---| 'FORCE'
---| 'IMPULSE'

---@alias SyngineBillboardMode
---| 'CAMERA_ALIGNED'
---| 'Y_ALIGNED'
---| 'FIXED'

---@alias SyngineZoneShape
---| 'BOX'
---| 'SPHERE'

---@alias SyngineKeybindType
---| 'keycode'
---| 'scancode'
---| 'mouse_button'

---@class SyngineRigidbodyParams
---@field mass? number Mass of the rigidbody. `0.0` lets Jolt derive it from the shape.
---@field friction? number Friction coefficient in the range `0.0..1.0`.
---@field restitution? number Bounciness coefficient in the range `0.0..1.0`.
---@field shape? SyngineRigidbodyShape Collision shape to create.
---@field shapeParameters? number[] Shape-specific dimensions.
---@field motionType? integer Optional Jolt motion type enum value.
---@field layer? integer Optional physics layer enum value.

---@class Keybind
---@field isPressed boolean True while the key/button is held.
---@field wasPressed boolean True for one frame when the key/button is pressed.
---@field wasReleased boolean True for one frame when the key/button is released.
---@field stateChanged boolean True for one frame whenever the state changes.
---@field onPressed? fun() Callback fired on press.
---@field onReleased? fun() Callback fired on release.
---@field onStateChanged? fun() Callback fired when the pressed state changes.
local Keybind = {}

---@class TransformComponent
local TransformComponent = {}

---Sets the world position of the game object.
---@param x number
---@param y number
---@param z number
function TransformComponent:SetPosition(x, y, z) end

---Sets rotation using Euler XYZ degrees.
---@param x number
---@param y number
---@param z number
function TransformComponent:SetRotationEuler(x, y, z) end

---Sets rotation using a quaternion.
---@param x number
---@param y number
---@param z number
---@param w number
function TransformComponent:SetRotationQuat(x, y, z, w) end

---Sets the scale of the game object.
---@param x number
---@param y number
---@param z number
function TransformComponent:SetScale(x, y, z) end

---Gets the world position.
---@return number x
---@return number y
---@return number z
function TransformComponent:GetPosition() end

---Gets the world scale.
---@return number x
---@return number y
---@return number z
function TransformComponent:GetScale() end

---Gets the world rotation in Euler XYZ degrees.
---@return number x
---@return number y
---@return number z
function TransformComponent:GetRotationEuler() end

---Gets the world rotation as a quaternion.
---@return number x
---@return number y
---@return number z
---@return number w
function TransformComponent:GetRotationQuat() end

---@class MeshComponent
local MeshComponent = {}

---@class RigidbodyComponent
local RigidbodyComponent = {}

---Applies force to the rigidbody.
---@param forceX number
---@param forceY number
---@param forceZ number
---@param mode? SyngineForceMode Defaults to `'FORCE'`.
function RigidbodyComponent:AddForce(forceX, forceY, forceZ, mode) end

---Applies force to the rigidbody at a world position.
---@param forceX number
---@param forceY number
---@param forceZ number
---@param x number
---@param y number
---@param z number
---@param mode? SyngineForceMode Defaults to `'FORCE'`.
function RigidbodyComponent:AddForceAtPosition(forceX, forceY, forceZ, x, y, z, mode) end

---Applies torque to the rigidbody.
---@param torqueX number
---@param torqueY number
---@param torqueZ number
---@param mode? SyngineForceMode Defaults to `'FORCE'`.
function RigidbodyComponent:AddTorque(torqueX, torqueY, torqueZ, mode) end

---@class BillboardComponent
local BillboardComponent = {}

---Sets the billboard rotation.
---@param x number
---@param y number
---@param z number
function BillboardComponent:SetRot(x, y, z) end

---Gets the billboard rotation.
---@return number x
---@return number y
---@return number z
function BillboardComponent:GetRot() end

---@class ZoneComponent
local ZoneComponent = {}

---Gets the zone shape.
---@return SyngineZoneShape shape
function ZoneComponent:GetShape() end

---Gets the zone position.
---@return number x
---@return number y
---@return number z
function ZoneComponent:GetPosition() end

---Sets the zone position.
---@param x number
---@param y number
---@param z number
function ZoneComponent:SetPosition(x, y, z) end

---Gets the zone size.
---@return number x
---@return number y
---@return number z
function ZoneComponent:GetSize() end

---Sets the zone size.
---@param x number
---@param y number
---@param z number
function ZoneComponent:SetSize(x, y, z) end

---Gets the zone rotation in Euler XYZ degrees.
---@return number x
---@return number y
---@return number z
function ZoneComponent:GetRotation() end

---Sets the zone rotation in Euler XYZ degrees.
---@param x number
---@param y number
---@param z number
function ZoneComponent:SetRotation(x, y, z) end

---Returns whether the zone is active.
---@return boolean active
function ZoneComponent:IsActive() end

---Enables or disables the zone.
---@param active boolean
function ZoneComponent:SetActive(active) end

---Returns whether the zone triggers only once.
---@return boolean oneShot
function ZoneComponent:IsOneShot() end

---Adds a tag to the zone.
---@param tag string
function ZoneComponent:AddTag(tag) end

---Removes a tag from the zone.
---@param tag string
function ZoneComponent:RemoveTag(tag) end

---Checks whether the zone has a tag.
---@param tag string
---@return boolean hasTag
function ZoneComponent:HasTag(tag) end

---Gets all tags on the zone.
---@return string[] tags
function ZoneComponent:GetTags() end

---Replaces the zone tag list.
---@param tags string[]
function ZoneComponent:SetTags(tags) end

---Checks whether a point is inside the zone.
---@param x number
---@param y number
---@param z number
---@return boolean isInside
function ZoneComponent:IsPointInZone(x, y, z) end

---Checks whether an object is inside the zone.
---@param obj GameObject
---@return boolean isInside
function ZoneComponent:IsObjectInZone(obj) end

---Returns one object inside the zone if available.
---@return GameObject|nil obj
function ZoneComponent:GetObjectInZone() end

---Returns all objects inside the zone.
---@return GameObject[] objects
function ZoneComponent:GetObjectsInZone() end

---Returns all objects inside the zone that match a tag.
---@param tag string
---@return GameObject[] objects
function ZoneComponent:GetObjectsInZoneByTag(tag) end

---Sets the callback fired when something enters the zone.
---@param callback fun()
function ZoneComponent:SetEntryCallback(callback) end

---Sets the callback fired when something exits the zone.
---@param callback fun()
function ZoneComponent:SetExitCallback(callback) end

---@class GameObject
---@field name string Human-readable object name.
---@field type string Shader type used by the object.
---@field enabled boolean Whether the object is enabled for update and rendering.
local GameObject = {}

---Adds a TransformComponent.
---@overload fun(self: GameObject, componentType: 'Transform'): TransformComponent?
---@overload fun(self: GameObject, componentType: 'TransformComponent'): TransformComponent?
---Adds a MeshComponent using `bundlePath, meshPath[, hasTextures]`.
---@overload fun(self: GameObject, componentType: 'Mesh', bundlePath: string, meshPath: string, hasTextures?: boolean): MeshComponent?
---@overload fun(self: GameObject, componentType: 'MeshComponent', bundlePath: string, meshPath: string, hasTextures?: boolean): MeshComponent?
---Adds a RigidbodyComponent using a parameter table.
---@overload fun(self: GameObject, componentType: 'Rigidbody', params?: SyngineRigidbodyParams): RigidbodyComponent?
---@overload fun(self: GameObject, componentType: 'RigidbodyComponent', params?: SyngineRigidbodyParams): RigidbodyComponent?
---Adds a BillboardComponent using `bundlePath, imagePath, mode, size`.
---@overload fun(self: GameObject, componentType: 'Billboard', bundlePath: string, imagePath: string, mode: SyngineBillboardMode, size: number): BillboardComponent?
---@overload fun(self: GameObject, componentType: 'BillboardComponent', bundlePath: string, imagePath: string, mode: SyngineBillboardMode, size: number): BillboardComponent?
---Adds a ZoneComponent using `shape, position, size[, oneShot]`.
---@overload fun(self: GameObject, componentType: 'Zone', shape: SyngineZoneShape, position: number[]|table, size: number[]|table, oneShot?: boolean): ZoneComponent?
---@overload fun(self: GameObject, componentType: 'ZoneComponent', shape: SyngineZoneShape, position: number[]|table, size: number[]|table, oneShot?: boolean): ZoneComponent?
---@param componentType SyngineComponentType
---@param ... any
---@return TransformComponent|MeshComponent|RigidbodyComponent|BillboardComponent|ZoneComponent|nil component
function GameObject:AddComponent(componentType, ...) end

---Gets an existing TransformComponent.
---@overload fun(self: GameObject, componentType: 'Transform'): TransformComponent?
---@overload fun(self: GameObject, componentType: 'TransformComponent'): TransformComponent?
---Gets an existing MeshComponent.
---@overload fun(self: GameObject, componentType: 'Mesh'): MeshComponent?
---@overload fun(self: GameObject, componentType: 'MeshComponent'): MeshComponent?
---Gets an existing RigidbodyComponent.
---@overload fun(self: GameObject, componentType: 'Rigidbody'): RigidbodyComponent?
---@overload fun(self: GameObject, componentType: 'RigidbodyComponent'): RigidbodyComponent?
---Gets an existing BillboardComponent.
---@overload fun(self: GameObject, componentType: 'Billboard'): BillboardComponent?
---@overload fun(self: GameObject, componentType: 'BillboardComponent'): BillboardComponent?
---Gets an existing ZoneComponent.
---@overload fun(self: GameObject, componentType: 'Zone'): ZoneComponent?
---@overload fun(self: GameObject, componentType: 'ZoneComponent'): ZoneComponent?
---@param componentType SyngineComponentType
---@return TransformComponent|MeshComponent|RigidbodyComponent|BillboardComponent|ZoneComponent|nil component
function GameObject:GetComponent(componentType) end

---General engine functions.
---@class syngine
syngine = {}

---Logs a message to the engine log.
---@param message string
function syngine.log(message) end

---Creates a keybind from a single key.
---@overload fun(key: string): Keybind
---@overload fun(key: string, type: SyngineKeybindType): Keybind
---@overload fun(key: string, mods: string[], type?: 'keycode'|'scancode'): Keybind
---@param key string
---@param typeOrMods? SyngineKeybindType|string[]
---@param shortcutType? 'keycode'|'scancode'
---@return Keybind keybind
function syngine.newKeybind(key, typeOrMods, shortcutType) end

---@class game
game = {}

---Enables or disables the default game object spawn set.
---@param disabled boolean
function game.setDefaultObjectsDisabled(disabled) end

---Scene and object creation helpers.
---@class scene
scene = {}

---Creates a new game object.
---@param name string
---@param shader? string Defaults to `'default'`.
---@param tag? string Defaults to `''`.
---@return GameObject obj
function scene.createGameObject(name, shader, tag) end

---Deletes a game object.
---@param obj GameObject
function scene.deleteGameObject(obj) end

---Gets a game object by name.
---@param name string
---@return GameObject|nil obj
function scene.getGameObject(name) end
